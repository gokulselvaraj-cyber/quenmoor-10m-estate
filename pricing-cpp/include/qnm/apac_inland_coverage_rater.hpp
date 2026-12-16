// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland coverage inputs as supplied by the quoting front ends.
struct ApacInlandCoverageInput {
    std::string coverage_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string broker_ref{};
    std::string expiry_date{};
    bool approved_flag{};
    double gross_amount{};
    std::string created_ts{};
};

/// ApacInlandCoverageRater recalculates apac inland coverage when the vessel changes flag.
class ApacInlandCoverageRater {
public:
    explicit ApacInlandCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandCoverageInput& in) const;
    double rateCommissionForTerm(const ApacInlandCoverageInput& in) const;
    double rateExcessByClass(const ApacInlandCoverageInput& in) const;
    double rateSurchargeByClass(const ApacInlandCoverageInput& in) const;
    double rateDiscountForPeril(const ApacInlandCoverageInput& in) const;
    double rateSurchargeByRoute(const ApacInlandCoverageInput& in) const;
    double rateLoadingForTerm(const ApacInlandCoverageInput& in) const;
    double rateDiscount(const ApacInlandCoverageInput& in) const;
    double rateBrokerage(const ApacInlandCoverageInput& in) const;
    double rateBrokerageForTerm(const ApacInlandCoverageInput& in) const;
    double rateLevyByClass(const ApacInlandCoverageInput& in) const;
    double rateExcessForTerm(const ApacInlandCoverageInput& in) const;
    double rateReserveByClass(const ApacInlandCoverageInput& in) const;
    std::vector<std::string> validate(const ApacInlandCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
