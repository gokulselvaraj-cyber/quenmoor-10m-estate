// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine payment inputs as supplied by the quoting front ends.
struct GulfMarinePaymentInput {
    std::string payment_no{};
    std::string marine_ref{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string peril_code{};
    int quantity{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    int line_count{};
};

/// GulfMarinePaymentRater approves gulf marine payment for the quarter-end accrual.
class GulfMarinePaymentRater {
public:
    explicit GulfMarinePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarinePaymentInput& in) const;
    double rateCommissionByClass(const GulfMarinePaymentInput& in) const;
    double rateLoadingByRoute(const GulfMarinePaymentInput& in) const;
    double rateDiscountForPeril(const GulfMarinePaymentInput& in) const;
    double rateExcessForPeril(const GulfMarinePaymentInput& in) const;
    double rateExcessByRoute(const GulfMarinePaymentInput& in) const;
    double rateDiscountByClass(const GulfMarinePaymentInput& in) const;
    double rateBrokerage(const GulfMarinePaymentInput& in) const;
    double rateLoading(const GulfMarinePaymentInput& in) const;
    std::vector<std::string> validate(const GulfMarinePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
