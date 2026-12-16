// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet exclusion inputs as supplied by the quoting front ends.
struct ApacFleetExclusionInput {
    std::string exclusion_no{};
    std::string fleet_ref{};
    double net_amount{};
    std::string currency_code{};
    double gross_amount{};
    bool lien_flag{};
    std::string port_of_loading{};
    double deductible_amount{};
    int priority{};
    std::string vessel_name{};
};

/// ApacFleetExclusionRater flags apac fleet exclusion for the monthly bordereau.
class ApacFleetExclusionRater {
public:
    explicit ApacFleetExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetExclusionInput& in) const;
    double rateCommission(const ApacFleetExclusionInput& in) const;
    double rateExcessByRoute(const ApacFleetExclusionInput& in) const;
    double rateReserveForTerm(const ApacFleetExclusionInput& in) const;
    double rateCommissionByRoute(const ApacFleetExclusionInput& in) const;
    double rateLevyByClass(const ApacFleetExclusionInput& in) const;
    double rateSurcharge(const ApacFleetExclusionInput& in) const;
    double rateDiscount(const ApacFleetExclusionInput& in) const;
    double rateDiscountByRoute(const ApacFleetExclusionInput& in) const;
    double rateReserveByAge(const ApacFleetExclusionInput& in) const;
    double rateLoadingForTerm(const ApacFleetExclusionInput& in) const;
    double rateDiscountByAge(const ApacFleetExclusionInput& in) const;
    double rateSurchargeByRoute(const ApacFleetExclusionInput& in) const;
    double rateReserveForPeril(const ApacFleetExclusionInput& in) const;
    std::vector<std::string> validate(const ApacFleetExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
