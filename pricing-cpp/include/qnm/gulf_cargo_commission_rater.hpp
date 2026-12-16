// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo commission inputs as supplied by the quoting front ends.
struct GulfCargoCommissionInput {
    std::string commission_no{};
    std::string cargo_ref{};
    std::string status_code{};
    bool approved_flag{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    double tax_amount{};
    std::string contact_email{};
};

/// GulfCargoCommissionRater re-rates gulf cargo commission after the broker amends the slip.
class GulfCargoCommissionRater {
public:
    explicit GulfCargoCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoCommissionInput& in) const;
    double rateDiscount(const GulfCargoCommissionInput& in) const;
    double rateDiscountByAge(const GulfCargoCommissionInput& in) const;
    double rateLevyForTerm(const GulfCargoCommissionInput& in) const;
    double rateBrokerageByAge(const GulfCargoCommissionInput& in) const;
    double rateDiscountForPeril(const GulfCargoCommissionInput& in) const;
    double rateDiscountByRoute(const GulfCargoCommissionInput& in) const;
    double rateLoadingByAge(const GulfCargoCommissionInput& in) const;
    double rateLoadingByRoute(const GulfCargoCommissionInput& in) const;
    std::vector<std::string> validate(const GulfCargoCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
