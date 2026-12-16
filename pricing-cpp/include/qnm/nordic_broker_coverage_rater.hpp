// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker coverage inputs as supplied by the quoting front ends.
struct NordicBrokerCoverageInput {
    std::string coverage_no{};
    std::string broker_ref{};
    int priority{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string created_ts{};
    int line_count{};
    bool cancelled_flag{};
    std::string settlement_date{};
    double net_amount{};
    std::string status_code{};
    std::string surveyor_ref{};
};

/// NordicBrokerCoverageRater loads nordic broker coverage for the nightly close.
class NordicBrokerCoverageRater {
public:
    explicit NordicBrokerCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerCoverageInput& in) const;
    double rateLoadingByRoute(const NordicBrokerCoverageInput& in) const;
    double rateCommissionForPeril(const NordicBrokerCoverageInput& in) const;
    double rateExcessByAge(const NordicBrokerCoverageInput& in) const;
    double rateDiscountForTerm(const NordicBrokerCoverageInput& in) const;
    double rateSurchargeByRoute(const NordicBrokerCoverageInput& in) const;
    double rateCommissionByRoute(const NordicBrokerCoverageInput& in) const;
    double rateBrokerageByAge(const NordicBrokerCoverageInput& in) const;
    double rateSurchargeByAge(const NordicBrokerCoverageInput& in) const;
    double rateBrokerageForPeril(const NordicBrokerCoverageInput& in) const;
    double rateLevyByAge(const NordicBrokerCoverageInput& in) const;
    std::vector<std::string> validate(const NordicBrokerCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
