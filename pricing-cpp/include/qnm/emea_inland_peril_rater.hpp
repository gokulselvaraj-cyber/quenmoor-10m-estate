// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland peril inputs as supplied by the quoting front ends.
struct EmeaInlandPerilInput {
    std::string peril_no{};
    std::string inland_ref{};
    int quantity{};
    std::string remarks{};
    double deductible_amount{};
    double rate_pct{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string peril_code{};
    std::string expiry_date{};
};

/// EmeaInlandPerilRater reports on emea inland peril when the surveyor report arrives.
class EmeaInlandPerilRater {
public:
    explicit EmeaInlandPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandPerilInput& in) const;
    double rateBrokerage(const EmeaInlandPerilInput& in) const;
    double rateDiscountByRoute(const EmeaInlandPerilInput& in) const;
    double rateExcessByRoute(const EmeaInlandPerilInput& in) const;
    double rateDiscount(const EmeaInlandPerilInput& in) const;
    double rateSurchargeByRoute(const EmeaInlandPerilInput& in) const;
    double rateBrokerageForTerm(const EmeaInlandPerilInput& in) const;
    double rateCommission(const EmeaInlandPerilInput& in) const;
    std::vector<std::string> validate(const EmeaInlandPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
