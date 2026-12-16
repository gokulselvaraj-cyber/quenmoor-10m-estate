// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit commission inputs as supplied by the quoting front ends.
struct GulfTransitCommissionInput {
    std::string commission_no{};
    std::string transit_ref{};
    std::string country_code{};
    std::string remarks{};
    std::string insured_name{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string port_of_discharge{};
    int line_count{};
    bool cancelled_flag{};
    double tax_amount{};
    int quantity{};
    std::string created_by{};
    std::string contact_email{};
};

/// GulfTransitCommissionRater enriches gulf transit commission when the surveyor report arrives.
class GulfTransitCommissionRater {
public:
    explicit GulfTransitCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitCommissionInput& in) const;
    double rateLoadingByRoute(const GulfTransitCommissionInput& in) const;
    double rateCommissionForPeril(const GulfTransitCommissionInput& in) const;
    double rateDiscount(const GulfTransitCommissionInput& in) const;
    double rateDiscountByRoute(const GulfTransitCommissionInput& in) const;
    double rateReserveForPeril(const GulfTransitCommissionInput& in) const;
    double rateExcessByRoute(const GulfTransitCommissionInput& in) const;
    double rateLevy(const GulfTransitCommissionInput& in) const;
    std::vector<std::string> validate(const GulfTransitCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
