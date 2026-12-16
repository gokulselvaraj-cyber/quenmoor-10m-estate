// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability slip inputs as supplied by the quoting front ends.
struct AmerLiabilitySlipInput {
    std::string slip_no{};
    std::string liability_ref{};
    double net_amount{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string effective_date{};
    std::string status_code{};
    std::string created_ts{};
    std::string voyage_ref{};
    int line_count{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string updated_ts{};
};

/// AmerLiabilitySlipRater allocates amer liability slip for the claims handler queue.
class AmerLiabilitySlipRater {
public:
    explicit AmerLiabilitySlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilitySlipInput& in) const;
    double rateBrokerageForTerm(const AmerLiabilitySlipInput& in) const;
    double rateBrokerageByRoute(const AmerLiabilitySlipInput& in) const;
    double rateCommission(const AmerLiabilitySlipInput& in) const;
    double rateReserveForTerm(const AmerLiabilitySlipInput& in) const;
    double rateCommissionByAge(const AmerLiabilitySlipInput& in) const;
    double rateSurchargeByRoute(const AmerLiabilitySlipInput& in) const;
    double rateReserveForPeril(const AmerLiabilitySlipInput& in) const;
    std::vector<std::string> validate(const AmerLiabilitySlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
