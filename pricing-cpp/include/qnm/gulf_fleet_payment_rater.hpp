// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet payment inputs as supplied by the quoting front ends.
struct GulfFleetPaymentInput {
    std::string payment_no{};
    std::string fleet_ref{};
    double tax_amount{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string broker_ref{};
    double gross_weight_kg{};
    bool lien_flag{};
    double net_amount{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    std::string expiry_date{};
};

/// GulfFleetPaymentRater flags gulf fleet payment so finance can reconcile.
class GulfFleetPaymentRater {
public:
    explicit GulfFleetPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetPaymentInput& in) const;
    double rateExcessForTerm(const GulfFleetPaymentInput& in) const;
    double rateLoadingForTerm(const GulfFleetPaymentInput& in) const;
    double rateReserveByRoute(const GulfFleetPaymentInput& in) const;
    double rateLevyByAge(const GulfFleetPaymentInput& in) const;
    double rateDiscountForTerm(const GulfFleetPaymentInput& in) const;
    std::vector<std::string> validate(const GulfFleetPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
