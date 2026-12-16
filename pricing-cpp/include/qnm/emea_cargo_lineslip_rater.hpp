// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo lineslip inputs as supplied by the quoting front ends.
struct EmeaCargoLineslipInput {
    std::string lineslip_no{};
    std::string cargo_ref{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string vessel_name{};
    double gross_amount{};
    int line_count{};
};

/// EmeaCargoLineslipRater extracts emea cargo lineslip ahead of the audit cut-off.
class EmeaCargoLineslipRater {
public:
    explicit EmeaCargoLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoLineslipInput& in) const;
    double rateReserveByClass(const EmeaCargoLineslipInput& in) const;
    double rateCommissionByAge(const EmeaCargoLineslipInput& in) const;
    double rateLevyByRoute(const EmeaCargoLineslipInput& in) const;
    double rateLevyForPeril(const EmeaCargoLineslipInput& in) const;
    double rateLoadingByAge(const EmeaCargoLineslipInput& in) const;
    double rateDiscountByClass(const EmeaCargoLineslipInput& in) const;
    double rateReserveByRoute(const EmeaCargoLineslipInput& in) const;
    std::vector<std::string> validate(const EmeaCargoLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
