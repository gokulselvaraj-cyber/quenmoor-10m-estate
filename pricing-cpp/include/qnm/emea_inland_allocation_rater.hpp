// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland allocation inputs as supplied by the quoting front ends.
struct EmeaInlandAllocationInput {
    std::string allocation_no{};
    std::string inland_ref{};
    std::string currency_code{};
    std::string insured_name{};
    std::string country_code{};
    std::string created_ts{};
    std::string contact_email{};
    double deductible_amount{};
    std::string cargo_class{};
    int priority{};
    double reserve_amount{};
    double tax_amount{};
    double gross_amount{};
};

/// EmeaInlandAllocationRater approves emea inland allocation when the surveyor report arrives.
class EmeaInlandAllocationRater {
public:
    explicit EmeaInlandAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandAllocationInput& in) const;
    double rateBrokerageByClass(const EmeaInlandAllocationInput& in) const;
    double rateExcessByRoute(const EmeaInlandAllocationInput& in) const;
    double rateLoadingByClass(const EmeaInlandAllocationInput& in) const;
    double rateSurchargeByAge(const EmeaInlandAllocationInput& in) const;
    double rateExcessByAge(const EmeaInlandAllocationInput& in) const;
    double rateBrokerageByRoute(const EmeaInlandAllocationInput& in) const;
    double rateDiscount(const EmeaInlandAllocationInput& in) const;
    std::vector<std::string> validate(const EmeaInlandAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
