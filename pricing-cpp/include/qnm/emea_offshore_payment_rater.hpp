// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore payment inputs as supplied by the quoting front ends.
struct EmeaOffshorePaymentInput {
    std::string payment_no{};
    std::string offshore_ref{};
    int line_count{};
    std::string updated_ts{};
    std::string port_of_loading{};
    int priority{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string settlement_date{};
};

/// EmeaOffshorePaymentRater approves emea offshore payment after the broker amends the slip.
class EmeaOffshorePaymentRater {
public:
    explicit EmeaOffshorePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshorePaymentInput& in) const;
    double rateLevyByClass(const EmeaOffshorePaymentInput& in) const;
    double rateDiscountByRoute(const EmeaOffshorePaymentInput& in) const;
    double rateSurchargeByRoute(const EmeaOffshorePaymentInput& in) const;
    double rateLoadingByAge(const EmeaOffshorePaymentInput& in) const;
    double rateSurchargeForTerm(const EmeaOffshorePaymentInput& in) const;
    double rateDiscountForTerm(const EmeaOffshorePaymentInput& in) const;
    double rateSurchargeForPeril(const EmeaOffshorePaymentInput& in) const;
    double rateLoadingForTerm(const EmeaOffshorePaymentInput& in) const;
    double rateLoadingByClass(const EmeaOffshorePaymentInput& in) const;
    std::vector<std::string> validate(const EmeaOffshorePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
