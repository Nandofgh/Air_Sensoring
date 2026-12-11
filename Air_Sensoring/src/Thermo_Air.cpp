// Based on ASHRAE's truncated polynomial equations of state for dry air and water vapor
// Reference: ASHRAE Handbook – Fundamentals, Ch. 1 (Psychrometrics), Hyland–Wexler correlation for p_ws
// For NIST polynomial verification on air properties: https://nist.gov

#include "Thermo_Air.h"


void ThermoCalc(float T_celsius, float P_kpascal, float phi_percent)
{
    // 1. Conversion to Kelvin
    float Tk = T_celsius + 273.15f;
    
    // 2. ASHRAE's polynomial for Psat of water (ln p_ws)
    float ln_pws = (-5800.2206 / Tk) 
                    + 1.3914993 
                    - (0.048640239 * Tk) 
                    + (4.1764768e-5 * pow(Tk, 2)) 
                    - (1.4452093e-8 * pow(Tk, 3)) 
                    + (6.5459673 * log(Tk));
    st_ThermoPop.f32_PWsat = exp(ln_pws)/1000.0f;

    // 3. Actual water-vapor partial pressure and Humidity ratio (W)
    float pw = st_ThermoPop.f32_PWsat * 1000.0f * (phi_percent / 100.0f);
    float W = 0.62198 * (pw / (P_kpascal*1000.0f - pw));

    // 4. Moist-air enthalpy (NIST/ASHRAE)
    float h_DryAir = (1.0044 * T_celsius) + (1.258e-5 * pow(T_celsius, 2)) + (4.67e-7 * pow(T_celsius, 3));
    float h_WaterVapor   = 2501.3 + (1.822 * T_celsius) + (6.31e-5 * pow(T_celsius, 2));
    st_ThermoPop.f32_Enthalpy = h_DryAir + (W * h_WaterVapor);

    // 5. Density as the sum of the dry-air and water-vapor partial densities (ideal-gas assumption, Z ≈ 1)
    // For extreme precision, we use the dry air and water vapor constants combined by molar fraction
    float Rd = 287.058;
    float Rv = 461.495;
    st_ThermoPop.f32_Density = ((P_kpascal*1000.0f - pw) / (Rd * Tk)) + (pw / (Rv * Tk));
    
}
