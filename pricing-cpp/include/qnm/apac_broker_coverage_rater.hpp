// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker coverage inputs as supplied by the quoting front ends.
struct ApacBrokerCoverageInput {
    std::string coverage_no{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string cargo_class{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string remarks{};
    double rate_pct{};
};

/// ApacBrokerCoverageRater flags apac broker coverage for sanction screening.
class ApacBrokerCoverageRater {
public:
    explicit ApacBrokerCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerCoverageInput& in) const;
    double rateBrokerageForPeril(const ApacBrokerCoverageInput& in) const;
    double rateLoadingByRoute(const ApacBrokerCoverageInput& in) const;
    double rateExcessByAge(const ApacBrokerCoverageInput& in) const;
    double rateCommissionByClass(const ApacBrokerCoverageInput& in) const;
    double rateDiscountByAge(const ApacBrokerCoverageInput& in) const;
    std::vector<std::string> validate(const ApacBrokerCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
