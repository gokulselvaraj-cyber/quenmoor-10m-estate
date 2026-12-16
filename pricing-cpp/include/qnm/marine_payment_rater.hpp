// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine payment inputs as supplied by the quoting front ends.
struct MarinePaymentInput {
    std::string payment_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string status_code{};
    int line_count{};
    std::string cargo_class{};
    std::string updated_ts{};
};

/// MarinePaymentRater loads marine payment ahead of the audit cut-off.
class MarinePaymentRater {
public:
    explicit MarinePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarinePaymentInput& in) const;
    double rateCommissionByRoute(const MarinePaymentInput& in) const;
    double rateExcessByClass(const MarinePaymentInput& in) const;
    double rateReserveForPeril(const MarinePaymentInput& in) const;
    double rateLoadingForTerm(const MarinePaymentInput& in) const;
    std::vector<std::string> validate(const MarinePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
