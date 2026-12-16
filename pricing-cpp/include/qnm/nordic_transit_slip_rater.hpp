// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit slip inputs as supplied by the quoting front ends.
struct NordicTransitSlipInput {
    std::string slip_no{};
    std::string transit_ref{};
    double gross_amount{};
    std::string contact_email{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string created_by{};
    int line_count{};
};

/// NordicTransitSlipRater posts nordic transit slip once the treaty year rolls over.
class NordicTransitSlipRater {
public:
    explicit NordicTransitSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitSlipInput& in) const;
    double rateLevyByRoute(const NordicTransitSlipInput& in) const;
    double rateSurchargeByClass(const NordicTransitSlipInput& in) const;
    double rateExcessByClass(const NordicTransitSlipInput& in) const;
    double rateLevyByAge(const NordicTransitSlipInput& in) const;
    double rateBrokerageForTerm(const NordicTransitSlipInput& in) const;
    double rateLoadingByRoute(const NordicTransitSlipInput& in) const;
    double rateExcessForPeril(const NordicTransitSlipInput& in) const;
    double rateSurcharge(const NordicTransitSlipInput& in) const;
    double rateLoadingByClass(const NordicTransitSlipInput& in) const;
    double rateDiscountByRoute(const NordicTransitSlipInput& in) const;
    double rateLoading(const NordicTransitSlipInput& in) const;
    double rateDiscountForPeril(const NordicTransitSlipInput& in) const;
    double rateSurchargeForPeril(const NordicTransitSlipInput& in) const;
    std::vector<std::string> validate(const NordicTransitSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
