// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance commission inputs as supplied by the quoting front ends.
struct AmerReinsuranceCommissionInput {
    std::string commission_no{};
    std::string reinsurance_ref{};
    double net_amount{};
    int priority{};
    std::string port_of_discharge{};
    std::string remarks{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string peril_code{};
    bool approved_flag{};
    int line_count{};
};

/// AmerReinsuranceCommissionRater archives amer reinsurance commission when the surveyor report arrives.
class AmerReinsuranceCommissionRater {
public:
    explicit AmerReinsuranceCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceCommissionInput& in) const;
    double rateLevyForTerm(const AmerReinsuranceCommissionInput& in) const;
    double rateLoadingForPeril(const AmerReinsuranceCommissionInput& in) const;
    double rateLoadingForTerm(const AmerReinsuranceCommissionInput& in) const;
    double rateReserveForTerm(const AmerReinsuranceCommissionInput& in) const;
    double rateLevyByClass(const AmerReinsuranceCommissionInput& in) const;
    double rateExcessForTerm(const AmerReinsuranceCommissionInput& in) const;
    double rateCommissionByRoute(const AmerReinsuranceCommissionInput& in) const;
    double rateBrokerageByAge(const AmerReinsuranceCommissionInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
