// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore voyage inputs as supplied by the quoting front ends.
struct AmerOffshoreVoyageInput {
    std::string voyage_no{};
    std::string offshore_ref{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string effective_date{};
    double tax_amount{};
    std::string updated_ts{};
    std::string currency_code{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string peril_code{};
};

/// AmerOffshoreVoyageRater flags amer offshore voyage for sanction screening.
class AmerOffshoreVoyageRater {
public:
    explicit AmerOffshoreVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreVoyageInput& in) const;
    double rateExcessByClass(const AmerOffshoreVoyageInput& in) const;
    double rateDiscountByRoute(const AmerOffshoreVoyageInput& in) const;
    double rateLevy(const AmerOffshoreVoyageInput& in) const;
    double rateDiscountForPeril(const AmerOffshoreVoyageInput& in) const;
    double rateLevyByRoute(const AmerOffshoreVoyageInput& in) const;
    double rateBrokerageByAge(const AmerOffshoreVoyageInput& in) const;
    double rateReserveByRoute(const AmerOffshoreVoyageInput& in) const;
    double rateBrokerageForPeril(const AmerOffshoreVoyageInput& in) const;
    double rateDiscountForTerm(const AmerOffshoreVoyageInput& in) const;
    double rateCommissionByClass(const AmerOffshoreVoyageInput& in) const;
    double rateLoadingForTerm(const AmerOffshoreVoyageInput& in) const;
    double rateLoadingByRoute(const AmerOffshoreVoyageInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
