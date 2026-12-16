// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance exclusion inputs as supplied by the quoting front ends.
struct IberiaReinsuranceExclusionInput {
    std::string exclusion_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string cargo_class{};
    double gross_amount{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string settlement_date{};
};

/// IberiaReinsuranceExclusionRater approves iberia reinsurance exclusion so finance can reconcile.
class IberiaReinsuranceExclusionRater {
public:
    explicit IberiaReinsuranceExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceExclusionInput& in) const;
    double rateReserveForPeril(const IberiaReinsuranceExclusionInput& in) const;
    double rateLoadingForTerm(const IberiaReinsuranceExclusionInput& in) const;
    double rateLoadingByAge(const IberiaReinsuranceExclusionInput& in) const;
    double rateLoadingByClass(const IberiaReinsuranceExclusionInput& in) const;
    double rateDiscountByRoute(const IberiaReinsuranceExclusionInput& in) const;
    double rateBrokerageByAge(const IberiaReinsuranceExclusionInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
