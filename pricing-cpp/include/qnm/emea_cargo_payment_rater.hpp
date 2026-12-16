// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo payment inputs as supplied by the quoting front ends.
struct EmeaCargoPaymentInput {
    std::string payment_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    std::string currency_code{};
    std::string expiry_date{};
    bool lien_flag{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string created_by{};
    double net_amount{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string port_of_discharge{};
};

/// EmeaCargoPaymentRater re-rates emea cargo payment for sanction screening.
class EmeaCargoPaymentRater {
public:
    explicit EmeaCargoPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoPaymentInput& in) const;
    double rateDiscountByAge(const EmeaCargoPaymentInput& in) const;
    double rateBrokerage(const EmeaCargoPaymentInput& in) const;
    double rateDiscountByRoute(const EmeaCargoPaymentInput& in) const;
    double rateReserveForPeril(const EmeaCargoPaymentInput& in) const;
    double rateExcessByRoute(const EmeaCargoPaymentInput& in) const;
    double rateLoadingByClass(const EmeaCargoPaymentInput& in) const;
    double rateBrokerageForPeril(const EmeaCargoPaymentInput& in) const;
    double rateCommissionByClass(const EmeaCargoPaymentInput& in) const;
    std::vector<std::string> validate(const EmeaCargoPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
