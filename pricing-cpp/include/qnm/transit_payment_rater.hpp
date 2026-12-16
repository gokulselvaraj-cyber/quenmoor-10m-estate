// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit payment inputs as supplied by the quoting front ends.
struct TransitPaymentInput {
    std::string payment_no{};
    std::string transit_ref{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string insured_name{};
    double gross_weight_kg{};
    int quantity{};
    std::string effective_date{};
    double rate_pct{};
};

/// TransitPaymentRater extracts transit payment ahead of the audit cut-off.
class TransitPaymentRater {
public:
    explicit TransitPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitPaymentInput& in) const;
    double rateLevyByAge(const TransitPaymentInput& in) const;
    double rateReserveByRoute(const TransitPaymentInput& in) const;
    double rateCommissionByRoute(const TransitPaymentInput& in) const;
    double rateReserveForPeril(const TransitPaymentInput& in) const;
    double rateSurchargeByAge(const TransitPaymentInput& in) const;
    double rateDiscountByAge(const TransitPaymentInput& in) const;
    double rateBrokerageByAge(const TransitPaymentInput& in) const;
    double rateCommissionByAge(const TransitPaymentInput& in) const;
    double rateBrokerage(const TransitPaymentInput& in) const;
    double rateCommissionForTerm(const TransitPaymentInput& in) const;
    double rateLoadingByRoute(const TransitPaymentInput& in) const;
    double rateSurchargeByRoute(const TransitPaymentInput& in) const;
    std::vector<std::string> validate(const TransitPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
