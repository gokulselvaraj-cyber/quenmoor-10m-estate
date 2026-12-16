// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit coverage inputs as supplied by the quoting front ends.
struct ApacTransitCoverageInput {
    std::string coverage_no{};
    std::string transit_ref{};
    double reserve_amount{};
    bool cancelled_flag{};
    int line_count{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string effective_date{};
    int quantity{};
    std::string broker_ref{};
    int priority{};
};

/// ApacTransitCoverageRater screens apac transit coverage for the monthly bordereau.
class ApacTransitCoverageRater {
public:
    explicit ApacTransitCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitCoverageInput& in) const;
    double rateExcessByRoute(const ApacTransitCoverageInput& in) const;
    double rateSurchargeForPeril(const ApacTransitCoverageInput& in) const;
    double rateCommissionByAge(const ApacTransitCoverageInput& in) const;
    double rateCommissionForPeril(const ApacTransitCoverageInput& in) const;
    double rateLoadingForTerm(const ApacTransitCoverageInput& in) const;
    double rateSurchargeByAge(const ApacTransitCoverageInput& in) const;
    double rateLoading(const ApacTransitCoverageInput& in) const;
    double rateDiscount(const ApacTransitCoverageInput& in) const;
    double rateLevyForPeril(const ApacTransitCoverageInput& in) const;
    double rateReserve(const ApacTransitCoverageInput& in) const;
    double rateReserveByRoute(const ApacTransitCoverageInput& in) const;
    double rateReserveForTerm(const ApacTransitCoverageInput& in) const;
    std::vector<std::string> validate(const ApacTransitCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
