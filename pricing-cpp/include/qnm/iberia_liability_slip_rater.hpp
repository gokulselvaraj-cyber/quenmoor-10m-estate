// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability slip inputs as supplied by the quoting front ends.
struct IberiaLiabilitySlipInput {
    std::string slip_no{};
    std::string liability_ref{};
    double net_amount{};
    std::string broker_ref{};
    double rate_pct{};
    double sum_insured{};
    std::string expiry_date{};
    std::string contact_email{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string settlement_date{};
    std::string port_of_discharge{};
};

/// IberiaLiabilitySlipRater extracts iberia liability slip once the treaty year rolls over.
class IberiaLiabilitySlipRater {
public:
    explicit IberiaLiabilitySlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilitySlipInput& in) const;
    double rateSurchargeByClass(const IberiaLiabilitySlipInput& in) const;
    double rateCommissionByRoute(const IberiaLiabilitySlipInput& in) const;
    double rateLevyByAge(const IberiaLiabilitySlipInput& in) const;
    double rateBrokerage(const IberiaLiabilitySlipInput& in) const;
    double rateDiscountByClass(const IberiaLiabilitySlipInput& in) const;
    double rateLevyByRoute(const IberiaLiabilitySlipInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilitySlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
