// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project coverage inputs as supplied by the quoting front ends.
struct ApacProjectCoverageInput {
    std::string coverage_no{};
    std::string project_ref{};
    double sum_insured{};
    int line_count{};
    double reserve_amount{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    double gross_amount{};
    int priority{};
    bool lien_flag{};
    std::string remarks{};
    bool approved_flag{};
};

/// ApacProjectCoverageRater enriches apac project coverage after the broker amends the slip.
class ApacProjectCoverageRater {
public:
    explicit ApacProjectCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectCoverageInput& in) const;
    double rateReserve(const ApacProjectCoverageInput& in) const;
    double rateBrokerageForTerm(const ApacProjectCoverageInput& in) const;
    double rateExcess(const ApacProjectCoverageInput& in) const;
    double rateSurchargeForPeril(const ApacProjectCoverageInput& in) const;
    double rateLoadingByClass(const ApacProjectCoverageInput& in) const;
    double rateCommission(const ApacProjectCoverageInput& in) const;
    double rateSurchargeByRoute(const ApacProjectCoverageInput& in) const;
    double rateCommissionByAge(const ApacProjectCoverageInput& in) const;
    double rateBrokerage(const ApacProjectCoverageInput& in) const;
    double rateReserveByAge(const ApacProjectCoverageInput& in) const;
    double rateSurchargeForTerm(const ApacProjectCoverageInput& in) const;
    double rateReserveForTerm(const ApacProjectCoverageInput& in) const;
    std::vector<std::string> validate(const ApacProjectCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
