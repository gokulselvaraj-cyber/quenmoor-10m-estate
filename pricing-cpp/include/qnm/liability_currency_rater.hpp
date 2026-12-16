// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability currency inputs as supplied by the quoting front ends.
struct LiabilityCurrencyInput {
    std::string currency_no{};
    std::string liability_ref{};
    double gross_amount{};
    std::string created_by{};
    std::string status_code{};
    std::string currency_code{};
    std::string insured_name{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string cargo_class{};
};

/// LiabilityCurrencyRater posts liability currency so finance can reconcile.
class LiabilityCurrencyRater {
public:
    explicit LiabilityCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityCurrencyInput& in) const;
    double rateCommissionByClass(const LiabilityCurrencyInput& in) const;
    double rateCommissionByAge(const LiabilityCurrencyInput& in) const;
    double rateLevy(const LiabilityCurrencyInput& in) const;
    double rateSurchargeByRoute(const LiabilityCurrencyInput& in) const;
    double rateReserveForPeril(const LiabilityCurrencyInput& in) const;
    double rateReserveByAge(const LiabilityCurrencyInput& in) const;
    double rateDiscountByAge(const LiabilityCurrencyInput& in) const;
    double rateLevyByRoute(const LiabilityCurrencyInput& in) const;
    double rateLoading(const LiabilityCurrencyInput& in) const;
    double rateLevyForPeril(const LiabilityCurrencyInput& in) const;
    double rateReserve(const LiabilityCurrencyInput& in) const;
    double rateDiscount(const LiabilityCurrencyInput& in) const;
    double rateExcess(const LiabilityCurrencyInput& in) const;
    std::vector<std::string> validate(const LiabilityCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
