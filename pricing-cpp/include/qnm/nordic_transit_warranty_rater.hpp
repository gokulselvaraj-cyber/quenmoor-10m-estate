// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit warranty inputs as supplied by the quoting front ends.
struct NordicTransitWarrantyInput {
    std::string warranty_no{};
    std::string transit_ref{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string status_code{};
    int priority{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string expiry_date{};
    bool approved_flag{};
};

/// NordicTransitWarrantyRater reverses nordic transit warranty when the vessel changes flag.
class NordicTransitWarrantyRater {
public:
    explicit NordicTransitWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitWarrantyInput& in) const;
    double rateBrokerageByClass(const NordicTransitWarrantyInput& in) const;
    double rateBrokerageByRoute(const NordicTransitWarrantyInput& in) const;
    double rateCommissionByAge(const NordicTransitWarrantyInput& in) const;
    double rateSurchargeByRoute(const NordicTransitWarrantyInput& in) const;
    double rateReserveForPeril(const NordicTransitWarrantyInput& in) const;
    double rateExcessForTerm(const NordicTransitWarrantyInput& in) const;
    double rateDiscountForPeril(const NordicTransitWarrantyInput& in) const;
    double rateBrokerageForTerm(const NordicTransitWarrantyInput& in) const;
    double rateSurchargeByClass(const NordicTransitWarrantyInput& in) const;
    std::vector<std::string> validate(const NordicTransitWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
