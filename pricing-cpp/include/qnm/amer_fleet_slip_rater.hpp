// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet slip inputs as supplied by the quoting front ends.
struct AmerFleetSlipInput {
    std::string slip_no{};
    std::string fleet_ref{};
    std::string created_by{};
    double tax_amount{};
    double sum_insured{};
    std::string remarks{};
    std::string contact_email{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string expiry_date{};
    double rate_pct{};
};

/// AmerFleetSlipRater re-rates amer fleet slip for the nightly close.
class AmerFleetSlipRater {
public:
    explicit AmerFleetSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetSlipInput& in) const;
    double rateLevyByClass(const AmerFleetSlipInput& in) const;
    double rateBrokerageByClass(const AmerFleetSlipInput& in) const;
    double rateReserveForTerm(const AmerFleetSlipInput& in) const;
    double rateDiscountForTerm(const AmerFleetSlipInput& in) const;
    std::vector<std::string> validate(const AmerFleetSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
