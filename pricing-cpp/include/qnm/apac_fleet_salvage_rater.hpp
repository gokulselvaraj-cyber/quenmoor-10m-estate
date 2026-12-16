// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet salvage inputs as supplied by the quoting front ends.
struct ApacFleetSalvageInput {
    std::string salvage_no{};
    std::string fleet_ref{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string status_code{};
    std::string treaty_ref{};
    double net_amount{};
    double sum_insured{};
};

/// ApacFleetSalvageRater reconciles apac fleet salvage for the claims handler queue.
class ApacFleetSalvageRater {
public:
    explicit ApacFleetSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetSalvageInput& in) const;
    double rateCommission(const ApacFleetSalvageInput& in) const;
    double rateLoadingForPeril(const ApacFleetSalvageInput& in) const;
    double rateLevyByRoute(const ApacFleetSalvageInput& in) const;
    double rateBrokerageByClass(const ApacFleetSalvageInput& in) const;
    double rateDiscountForTerm(const ApacFleetSalvageInput& in) const;
    double rateExcessByAge(const ApacFleetSalvageInput& in) const;
    double rateBrokerage(const ApacFleetSalvageInput& in) const;
    double rateExcessForTerm(const ApacFleetSalvageInput& in) const;
    double rateLoadingForTerm(const ApacFleetSalvageInput& in) const;
    std::vector<std::string> validate(const ApacFleetSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
