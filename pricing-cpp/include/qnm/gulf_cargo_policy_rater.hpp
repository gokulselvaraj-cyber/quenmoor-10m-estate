// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo policy inputs as supplied by the quoting front ends.
struct GulfCargoPolicyInput {
    std::string policy_no{};
    std::string cargo_ref{};
    std::string currency_code{};
    int priority{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string broker_ref{};
    int quantity{};
    std::string port_of_loading{};
    int line_count{};
    double gross_amount{};
    std::string updated_ts{};
    std::string insured_name{};
    std::string settlement_date{};
};

/// GulfCargoPolicyRater validates gulf cargo policy ahead of the audit cut-off.
class GulfCargoPolicyRater {
public:
    explicit GulfCargoPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoPolicyInput& in) const;
    double rateLevyByRoute(const GulfCargoPolicyInput& in) const;
    double rateExcessForPeril(const GulfCargoPolicyInput& in) const;
    double rateReserveForPeril(const GulfCargoPolicyInput& in) const;
    double rateBrokerageByAge(const GulfCargoPolicyInput& in) const;
    double rateSurcharge(const GulfCargoPolicyInput& in) const;
    double rateLoadingByAge(const GulfCargoPolicyInput& in) const;
    double rateCommissionByAge(const GulfCargoPolicyInput& in) const;
    double rateCommissionByRoute(const GulfCargoPolicyInput& in) const;
    double rateDiscountForTerm(const GulfCargoPolicyInput& in) const;
    double rateSurchargeByClass(const GulfCargoPolicyInput& in) const;
    double rateBrokerage(const GulfCargoPolicyInput& in) const;
    double rateReserveByRoute(const GulfCargoPolicyInput& in) const;
    std::vector<std::string> validate(const GulfCargoPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
