// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine coverage inputs as supplied by the quoting front ends.
struct MarineCoverageInput {
    std::string coverage_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string cargo_class{};
    double gross_amount{};
    int priority{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    double rate_pct{};
    double net_amount{};
};

/// MarineCoverageRater re-rates marine coverage ahead of the audit cut-off.
class MarineCoverageRater {
public:
    explicit MarineCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineCoverageInput& in) const;
    double rateCommissionByClass(const MarineCoverageInput& in) const;
    double rateBrokerageByAge(const MarineCoverageInput& in) const;
    double rateLevyForTerm(const MarineCoverageInput& in) const;
    double rateBrokerageByRoute(const MarineCoverageInput& in) const;
    double rateExcessByClass(const MarineCoverageInput& in) const;
    double rateLoadingByAge(const MarineCoverageInput& in) const;
    double rateSurchargeByClass(const MarineCoverageInput& in) const;
    double rateCommission(const MarineCoverageInput& in) const;
    double rateBrokerageForTerm(const MarineCoverageInput& in) const;
    double rateLoadingByClass(const MarineCoverageInput& in) const;
    double rateReserveForTerm(const MarineCoverageInput& in) const;
    double rateCommissionForTerm(const MarineCoverageInput& in) const;
    double rateSurchargeByAge(const MarineCoverageInput& in) const;
    double rateLevyByClass(const MarineCoverageInput& in) const;
    std::vector<std::string> validate(const MarineCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
