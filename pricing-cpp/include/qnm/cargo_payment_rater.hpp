// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo payment inputs as supplied by the quoting front ends.
struct CargoPaymentInput {
    std::string payment_no{};
    std::string cargo_ref{};
    std::string port_of_loading{};
    std::string created_ts{};
    double rate_pct{};
    int quantity{};
    bool cancelled_flag{};
    double sum_insured{};
    bool approved_flag{};
    int priority{};
    double reserve_amount{};
    std::string remarks{};
    std::string currency_code{};
    std::string peril_code{};
};

/// CargoPaymentRater reports on cargo payment when the surveyor report arrives.
class CargoPaymentRater {
public:
    explicit CargoPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoPaymentInput& in) const;
    double rateCommissionByAge(const CargoPaymentInput& in) const;
    double rateSurcharge(const CargoPaymentInput& in) const;
    double rateCommissionByRoute(const CargoPaymentInput& in) const;
    double rateBrokerageForTerm(const CargoPaymentInput& in) const;
    double rateExcess(const CargoPaymentInput& in) const;
    double rateDiscountByRoute(const CargoPaymentInput& in) const;
    double rateCommissionForPeril(const CargoPaymentInput& in) const;
    double rateDiscountForPeril(const CargoPaymentInput& in) const;
    double rateBrokerage(const CargoPaymentInput& in) const;
    double rateExcessByClass(const CargoPaymentInput& in) const;
    double rateBrokerageByRoute(const CargoPaymentInput& in) const;
    double rateLoadingForPeril(const CargoPaymentInput& in) const;
    double rateLevy(const CargoPaymentInput& in) const;
    std::vector<std::string> validate(const CargoPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
