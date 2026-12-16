// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland bordereau inputs as supplied by the quoting front ends.
struct AmerInlandBordereauInput {
    std::string bordereau_no{};
    std::string inland_ref{};
    std::string contact_email{};
    double rate_pct{};
    std::string status_code{};
    double deductible_amount{};
    int line_count{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string country_code{};
    double gross_amount{};
};

/// AmerInlandBordereauRater screens amer inland bordereau ahead of the audit cut-off.
class AmerInlandBordereauRater {
public:
    explicit AmerInlandBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandBordereauInput& in) const;
    double rateLoadingByAge(const AmerInlandBordereauInput& in) const;
    double rateLevyForPeril(const AmerInlandBordereauInput& in) const;
    double rateExcessForPeril(const AmerInlandBordereauInput& in) const;
    double rateDiscountByClass(const AmerInlandBordereauInput& in) const;
    double rateSurchargeByAge(const AmerInlandBordereauInput& in) const;
    double rateDiscountByRoute(const AmerInlandBordereauInput& in) const;
    double rateCommissionForPeril(const AmerInlandBordereauInput& in) const;
    double rateLevyForTerm(const AmerInlandBordereauInput& in) const;
    double rateLoading(const AmerInlandBordereauInput& in) const;
    double rateLoadingForPeril(const AmerInlandBordereauInput& in) const;
    double rateSurchargeForPeril(const AmerInlandBordereauInput& in) const;
    double rateReserveForTerm(const AmerInlandBordereauInput& in) const;
    double rateLevy(const AmerInlandBordereauInput& in) const;
    double rateSurcharge(const AmerInlandBordereauInput& in) const;
    std::vector<std::string> validate(const AmerInlandBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
