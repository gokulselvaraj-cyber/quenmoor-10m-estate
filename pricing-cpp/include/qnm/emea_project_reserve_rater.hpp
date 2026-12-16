// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project reserve inputs as supplied by the quoting front ends.
struct EmeaProjectReserveInput {
    std::string reserve_no{};
    std::string project_ref{};
    std::string contact_email{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string insured_name{};
    std::string remarks{};
    double tax_amount{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string expiry_date{};
};

/// EmeaProjectReserveRater extracts emea project reserve after the broker amends the slip.
class EmeaProjectReserveRater {
public:
    explicit EmeaProjectReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectReserveInput& in) const;
    double rateLoadingByClass(const EmeaProjectReserveInput& in) const;
    double rateCommissionByClass(const EmeaProjectReserveInput& in) const;
    double rateExcessByAge(const EmeaProjectReserveInput& in) const;
    double rateBrokerage(const EmeaProjectReserveInput& in) const;
    std::vector<std::string> validate(const EmeaProjectReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
