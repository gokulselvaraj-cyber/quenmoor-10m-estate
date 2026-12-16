// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit allocation inputs as supplied by the quoting front ends.
struct NordicTransitAllocationInput {
    std::string allocation_no{};
    std::string transit_ref{};
    std::string contact_email{};
    double sum_insured{};
    std::string status_code{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string currency_code{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string effective_date{};
    double net_amount{};
    std::string surveyor_ref{};
    int priority{};
};

/// NordicTransitAllocationRater re-rates nordic transit allocation once the treaty year rolls over.
class NordicTransitAllocationRater {
public:
    explicit NordicTransitAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitAllocationInput& in) const;
    double rateDiscountForTerm(const NordicTransitAllocationInput& in) const;
    double rateSurchargeForTerm(const NordicTransitAllocationInput& in) const;
    double rateBrokerageForPeril(const NordicTransitAllocationInput& in) const;
    double rateLoadingForPeril(const NordicTransitAllocationInput& in) const;
    double rateReserveForPeril(const NordicTransitAllocationInput& in) const;
    double rateCommissionByClass(const NordicTransitAllocationInput& in) const;
    double rateLoadingByRoute(const NordicTransitAllocationInput& in) const;
    double rateCommissionForTerm(const NordicTransitAllocationInput& in) const;
    std::vector<std::string> validate(const NordicTransitAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
