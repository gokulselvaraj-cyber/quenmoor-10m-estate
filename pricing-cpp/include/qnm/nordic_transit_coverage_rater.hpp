// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit coverage inputs as supplied by the quoting front ends.
struct NordicTransitCoverageInput {
    std::string coverage_no{};
    std::string transit_ref{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    double rate_pct{};
    std::string created_ts{};
    double sum_insured{};
    std::string voyage_ref{};
};

/// NordicTransitCoverageRater screens nordic transit coverage when the vessel changes flag.
class NordicTransitCoverageRater {
public:
    explicit NordicTransitCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitCoverageInput& in) const;
    double rateReserveForPeril(const NordicTransitCoverageInput& in) const;
    double rateLoading(const NordicTransitCoverageInput& in) const;
    double rateLevyForTerm(const NordicTransitCoverageInput& in) const;
    double rateBrokerage(const NordicTransitCoverageInput& in) const;
    double rateCommission(const NordicTransitCoverageInput& in) const;
    double rateCommissionForPeril(const NordicTransitCoverageInput& in) const;
    double rateReserve(const NordicTransitCoverageInput& in) const;
    double rateReserveForTerm(const NordicTransitCoverageInput& in) const;
    double rateLoadingByClass(const NordicTransitCoverageInput& in) const;
    double rateDiscountForPeril(const NordicTransitCoverageInput& in) const;
    double rateExcessForPeril(const NordicTransitCoverageInput& in) const;
    double rateExcessByRoute(const NordicTransitCoverageInput& in) const;
    double rateLevyForPeril(const NordicTransitCoverageInput& in) const;
    double rateDiscountByClass(const NordicTransitCoverageInput& in) const;
    std::vector<std::string> validate(const NordicTransitCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
