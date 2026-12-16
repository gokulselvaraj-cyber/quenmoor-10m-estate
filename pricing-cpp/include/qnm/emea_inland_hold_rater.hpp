// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland hold inputs as supplied by the quoting front ends.
struct EmeaInlandHoldInput {
    std::string hold_no{};
    std::string inland_ref{};
    std::string expiry_date{};
    std::string remarks{};
    std::string currency_code{};
    std::string cargo_class{};
    double sum_insured{};
    double gross_amount{};
    int priority{};
};

/// EmeaInlandHoldRater enriches emea inland hold after the broker amends the slip.
class EmeaInlandHoldRater {
public:
    explicit EmeaInlandHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandHoldInput& in) const;
    double rateDiscountForTerm(const EmeaInlandHoldInput& in) const;
    double rateSurchargeByClass(const EmeaInlandHoldInput& in) const;
    double rateSurcharge(const EmeaInlandHoldInput& in) const;
    double rateDiscountByAge(const EmeaInlandHoldInput& in) const;
    double rateLevyByRoute(const EmeaInlandHoldInput& in) const;
    double rateReserve(const EmeaInlandHoldInput& in) const;
    double rateLevyByClass(const EmeaInlandHoldInput& in) const;
    double rateReserveByAge(const EmeaInlandHoldInput& in) const;
    double rateExcessByClass(const EmeaInlandHoldInput& in) const;
    double rateDiscountByRoute(const EmeaInlandHoldInput& in) const;
    double rateReserveForPeril(const EmeaInlandHoldInput& in) const;
    double rateLevy(const EmeaInlandHoldInput& in) const;
    double rateBrokerageByClass(const EmeaInlandHoldInput& in) const;
    double rateDiscount(const EmeaInlandHoldInput& in) const;
    std::vector<std::string> validate(const EmeaInlandHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
