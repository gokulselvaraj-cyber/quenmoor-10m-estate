// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland payment inputs as supplied by the quoting front ends.
struct EmeaInlandPaymentInput {
    std::string payment_no{};
    std::string inland_ref{};
    double rate_pct{};
    std::string expiry_date{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string created_by{};
    std::string remarks{};
    int line_count{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string status_code{};
};

/// EmeaInlandPaymentRater extracts emea inland payment for the nightly close.
class EmeaInlandPaymentRater {
public:
    explicit EmeaInlandPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandPaymentInput& in) const;
    double rateBrokerageForTerm(const EmeaInlandPaymentInput& in) const;
    double rateReserveByClass(const EmeaInlandPaymentInput& in) const;
    double rateBrokerageForPeril(const EmeaInlandPaymentInput& in) const;
    double rateSurchargeForPeril(const EmeaInlandPaymentInput& in) const;
    double rateCommissionForPeril(const EmeaInlandPaymentInput& in) const;
    double rateSurchargeForTerm(const EmeaInlandPaymentInput& in) const;
    std::vector<std::string> validate(const EmeaInlandPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
