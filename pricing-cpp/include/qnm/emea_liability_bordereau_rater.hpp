// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability bordereau inputs as supplied by the quoting front ends.
struct EmeaLiabilityBordereauInput {
    std::string bordereau_no{};
    std::string liability_ref{};
    std::string status_code{};
    std::string port_of_discharge{};
    int priority{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string contact_email{};
    bool lien_flag{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
};

/// EmeaLiabilityBordereauRater allocates emea liability bordereau once the treaty year rolls over.
class EmeaLiabilityBordereauRater {
public:
    explicit EmeaLiabilityBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityBordereauInput& in) const;
    double rateLevyForPeril(const EmeaLiabilityBordereauInput& in) const;
    double rateLevyByRoute(const EmeaLiabilityBordereauInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityBordereauInput& in) const;
    double rateLevyByAge(const EmeaLiabilityBordereauInput& in) const;
    double rateLoadingForPeril(const EmeaLiabilityBordereauInput& in) const;
    double rateLevy(const EmeaLiabilityBordereauInput& in) const;
    double rateSurchargeByClass(const EmeaLiabilityBordereauInput& in) const;
    double rateLoadingByRoute(const EmeaLiabilityBordereauInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityBordereauInput& in) const;
    double rateDiscountForPeril(const EmeaLiabilityBordereauInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
