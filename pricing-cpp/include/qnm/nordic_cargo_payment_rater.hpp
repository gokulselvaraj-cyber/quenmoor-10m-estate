// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo payment inputs as supplied by the quoting front ends.
struct NordicCargoPaymentInput {
    std::string payment_no{};
    std::string cargo_ref{};
    double sum_insured{};
    std::string created_ts{};
    std::string insured_name{};
    double gross_weight_kg{};
    int quantity{};
    std::string updated_ts{};
    int line_count{};
};

/// NordicCargoPaymentRater enriches nordic cargo payment for the claims handler queue.
class NordicCargoPaymentRater {
public:
    explicit NordicCargoPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoPaymentInput& in) const;
    double rateSurcharge(const NordicCargoPaymentInput& in) const;
    double rateExcessForPeril(const NordicCargoPaymentInput& in) const;
    double rateLoadingByAge(const NordicCargoPaymentInput& in) const;
    double rateLevyByAge(const NordicCargoPaymentInput& in) const;
    double rateDiscountByClass(const NordicCargoPaymentInput& in) const;
    double rateDiscountByAge(const NordicCargoPaymentInput& in) const;
    double rateCommissionByRoute(const NordicCargoPaymentInput& in) const;
    double rateReserveForPeril(const NordicCargoPaymentInput& in) const;
    double rateExcessByRoute(const NordicCargoPaymentInput& in) const;
    double rateBrokerageByClass(const NordicCargoPaymentInput& in) const;
    double rateExcessByClass(const NordicCargoPaymentInput& in) const;
    double rateDiscount(const NordicCargoPaymentInput& in) const;
    double rateBrokerage(const NordicCargoPaymentInput& in) const;
    std::vector<std::string> validate(const NordicCargoPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
