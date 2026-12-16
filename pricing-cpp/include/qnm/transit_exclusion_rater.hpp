// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit exclusion inputs as supplied by the quoting front ends.
struct TransitExclusionInput {
    std::string exclusion_no{};
    std::string transit_ref{};
    std::string status_code{};
    int quantity{};
    double deductible_amount{};
    std::string created_by{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string treaty_ref{};
    int priority{};
    double net_amount{};
    std::string peril_code{};
};

/// TransitExclusionRater flags transit exclusion so finance can reconcile.
class TransitExclusionRater {
public:
    explicit TransitExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitExclusionInput& in) const;
    double rateCommissionForTerm(const TransitExclusionInput& in) const;
    double rateBrokerageByAge(const TransitExclusionInput& in) const;
    double rateBrokerageForPeril(const TransitExclusionInput& in) const;
    double rateReserveByRoute(const TransitExclusionInput& in) const;
    std::vector<std::string> validate(const TransitExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
