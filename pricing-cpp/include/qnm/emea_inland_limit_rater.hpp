// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland limit inputs as supplied by the quoting front ends.
struct EmeaInlandLimitInput {
    std::string limit_no{};
    std::string inland_ref{};
    std::string voyage_ref{};
    std::string expiry_date{};
    double gross_amount{};
    int priority{};
    std::string created_ts{};
    int line_count{};
    std::string surveyor_ref{};
    bool approved_flag{};
    double tax_amount{};
};

/// EmeaInlandLimitRater posts emea inland limit for sanction screening.
class EmeaInlandLimitRater {
public:
    explicit EmeaInlandLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandLimitInput& in) const;
    double rateSurchargeForTerm(const EmeaInlandLimitInput& in) const;
    double rateDiscountByClass(const EmeaInlandLimitInput& in) const;
    double rateSurcharge(const EmeaInlandLimitInput& in) const;
    double rateExcessByRoute(const EmeaInlandLimitInput& in) const;
    double rateDiscountForTerm(const EmeaInlandLimitInput& in) const;
    double rateReserveByAge(const EmeaInlandLimitInput& in) const;
    double rateReserveByClass(const EmeaInlandLimitInput& in) const;
    double rateBrokerageForTerm(const EmeaInlandLimitInput& in) const;
    std::vector<std::string> validate(const EmeaInlandLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
