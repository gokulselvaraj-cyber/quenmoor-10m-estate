// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit carrier inputs as supplied by the quoting front ends.
struct ApacTransitCarrierInput {
    std::string carrier_no{};
    std::string transit_ref{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string port_of_discharge{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string currency_code{};
    std::string treaty_ref{};
};

/// ApacTransitCarrierRater reconciles apac transit carrier ahead of the audit cut-off.
class ApacTransitCarrierRater {
public:
    explicit ApacTransitCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitCarrierInput& in) const;
    double rateBrokerageByAge(const ApacTransitCarrierInput& in) const;
    double rateReserveByRoute(const ApacTransitCarrierInput& in) const;
    double rateDiscountForTerm(const ApacTransitCarrierInput& in) const;
    double rateSurcharge(const ApacTransitCarrierInput& in) const;
    double rateSurchargeByClass(const ApacTransitCarrierInput& in) const;
    double rateLevyByRoute(const ApacTransitCarrierInput& in) const;
    double rateExcessByRoute(const ApacTransitCarrierInput& in) const;
    double rateCommissionByAge(const ApacTransitCarrierInput& in) const;
    double rateReserveByAge(const ApacTransitCarrierInput& in) const;
    double rateExcessByClass(const ApacTransitCarrierInput& in) const;
    double rateBrokerageByClass(const ApacTransitCarrierInput& in) const;
    double rateLoading(const ApacTransitCarrierInput& in) const;
    double rateLoadingByClass(const ApacTransitCarrierInput& in) const;
    double rateBrokerage(const ApacTransitCarrierInput& in) const;
    std::vector<std::string> validate(const ApacTransitCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
