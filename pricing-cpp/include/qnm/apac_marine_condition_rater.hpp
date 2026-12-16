// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine condition inputs as supplied by the quoting front ends.
struct ApacMarineConditionInput {
    std::string condition_no{};
    std::string marine_ref{};
    double gross_amount{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string remarks{};
    bool approved_flag{};
    std::string cargo_class{};
    bool lien_flag{};
};

/// ApacMarineConditionRater approves apac marine condition so finance can reconcile.
class ApacMarineConditionRater {
public:
    explicit ApacMarineConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineConditionInput& in) const;
    double rateReserveByAge(const ApacMarineConditionInput& in) const;
    double rateBrokerageByRoute(const ApacMarineConditionInput& in) const;
    double rateLoading(const ApacMarineConditionInput& in) const;
    double rateExcessByRoute(const ApacMarineConditionInput& in) const;
    double rateLoadingByAge(const ApacMarineConditionInput& in) const;
    double rateLevyForTerm(const ApacMarineConditionInput& in) const;
    std::vector<std::string> validate(const ApacMarineConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
