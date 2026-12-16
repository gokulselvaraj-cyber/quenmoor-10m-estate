// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit warranty inputs as supplied by the quoting front ends.
struct EmeaTransitWarrantyInput {
    std::string warranty_no{};
    std::string transit_ref{};
    int line_count{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string settlement_date{};
    double reserve_amount{};
    std::string effective_date{};
    std::string treaty_ref{};
};

/// EmeaTransitWarrantyRater approves emea transit warranty when the vessel changes flag.
class EmeaTransitWarrantyRater {
public:
    explicit EmeaTransitWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitWarrantyInput& in) const;
    double rateDiscountByRoute(const EmeaTransitWarrantyInput& in) const;
    double rateReserveByClass(const EmeaTransitWarrantyInput& in) const;
    double rateReserveForTerm(const EmeaTransitWarrantyInput& in) const;
    double rateSurchargeByAge(const EmeaTransitWarrantyInput& in) const;
    double rateSurcharge(const EmeaTransitWarrantyInput& in) const;
    double rateBrokerageByRoute(const EmeaTransitWarrantyInput& in) const;
    double rateLevyByClass(const EmeaTransitWarrantyInput& in) const;
    std::vector<std::string> validate(const EmeaTransitWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
