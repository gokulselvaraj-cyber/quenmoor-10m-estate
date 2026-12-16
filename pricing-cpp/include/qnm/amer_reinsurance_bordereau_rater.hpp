// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance bordereau inputs as supplied by the quoting front ends.
struct AmerReinsuranceBordereauInput {
    std::string bordereau_no{};
    std::string reinsurance_ref{};
    std::string port_of_discharge{};
    std::string country_code{};
    int priority{};
    std::string treaty_ref{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string effective_date{};
};

/// AmerReinsuranceBordereauRater reverses amer reinsurance bordereau after the broker amends the slip.
class AmerReinsuranceBordereauRater {
public:
    explicit AmerReinsuranceBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceBordereauInput& in) const;
    double rateLoadingByClass(const AmerReinsuranceBordereauInput& in) const;
    double rateDiscount(const AmerReinsuranceBordereauInput& in) const;
    double rateCommissionForTerm(const AmerReinsuranceBordereauInput& in) const;
    double rateReserve(const AmerReinsuranceBordereauInput& in) const;
    double rateReserveByAge(const AmerReinsuranceBordereauInput& in) const;
    double rateBrokerageByClass(const AmerReinsuranceBordereauInput& in) const;
    double rateSurchargeByAge(const AmerReinsuranceBordereauInput& in) const;
    double rateReserveForTerm(const AmerReinsuranceBordereauInput& in) const;
    double rateLevyForPeril(const AmerReinsuranceBordereauInput& in) const;
    double rateExcessForTerm(const AmerReinsuranceBordereauInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceBordereauInput& in) const;
    double rateCommissionByClass(const AmerReinsuranceBordereauInput& in) const;
    double rateExcessByRoute(const AmerReinsuranceBordereauInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
