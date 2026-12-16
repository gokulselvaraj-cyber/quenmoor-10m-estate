// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine payment inputs as supplied by the quoting front ends.
struct NordicMarinePaymentInput {
    std::string payment_no{};
    std::string marine_ref{};
    std::string remarks{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    std::string contact_email{};
    double sum_insured{};
    int quantity{};
};

/// NordicMarinePaymentRater extracts nordic marine payment for the quarter-end accrual.
class NordicMarinePaymentRater {
public:
    explicit NordicMarinePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarinePaymentInput& in) const;
    double rateBrokerageByAge(const NordicMarinePaymentInput& in) const;
    double rateDiscountForPeril(const NordicMarinePaymentInput& in) const;
    double rateCommission(const NordicMarinePaymentInput& in) const;
    double rateReserveForTerm(const NordicMarinePaymentInput& in) const;
    double rateExcess(const NordicMarinePaymentInput& in) const;
    double rateSurcharge(const NordicMarinePaymentInput& in) const;
    double rateLevyByClass(const NordicMarinePaymentInput& in) const;
    double rateBrokerageByRoute(const NordicMarinePaymentInput& in) const;
    double rateSurchargeByClass(const NordicMarinePaymentInput& in) const;
    std::vector<std::string> validate(const NordicMarinePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
