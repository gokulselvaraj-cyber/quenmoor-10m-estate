// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker warranty inputs as supplied by the quoting front ends.
struct NordicBrokerWarrantyInput {
    std::string warranty_no{};
    std::string broker_ref{};
    std::string country_code{};
    std::string status_code{};
    double reserve_amount{};
    int line_count{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string treaty_ref{};
    std::string currency_code{};
    double rate_pct{};
};

/// NordicBrokerWarrantyRater reconciles nordic broker warranty after the broker amends the slip.
class NordicBrokerWarrantyRater {
public:
    explicit NordicBrokerWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerWarrantyInput& in) const;
    double rateExcessForTerm(const NordicBrokerWarrantyInput& in) const;
    double rateExcessForPeril(const NordicBrokerWarrantyInput& in) const;
    double rateReserveForPeril(const NordicBrokerWarrantyInput& in) const;
    double rateSurcharge(const NordicBrokerWarrantyInput& in) const;
    double rateCommissionByRoute(const NordicBrokerWarrantyInput& in) const;
    double rateReserveByRoute(const NordicBrokerWarrantyInput& in) const;
    double rateLevyForTerm(const NordicBrokerWarrantyInput& in) const;
    double rateLevyByRoute(const NordicBrokerWarrantyInput& in) const;
    double rateLevyByClass(const NordicBrokerWarrantyInput& in) const;
    std::vector<std::string> validate(const NordicBrokerWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
