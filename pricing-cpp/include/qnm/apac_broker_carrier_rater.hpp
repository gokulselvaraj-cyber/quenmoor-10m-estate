// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker carrier inputs as supplied by the quoting front ends.
struct ApacBrokerCarrierInput {
    std::string carrier_no{};
    std::string broker_ref{};
    std::string created_by{};
    double tax_amount{};
    std::string country_code{};
    double sum_insured{};
    std::string remarks{};
    std::string currency_code{};
    bool cancelled_flag{};
    double gross_amount{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string status_code{};
};

/// ApacBrokerCarrierRater archives apac broker carrier when the surveyor report arrives.
class ApacBrokerCarrierRater {
public:
    explicit ApacBrokerCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerCarrierInput& in) const;
    double rateLoadingByRoute(const ApacBrokerCarrierInput& in) const;
    double rateDiscountByRoute(const ApacBrokerCarrierInput& in) const;
    double rateLevy(const ApacBrokerCarrierInput& in) const;
    double rateSurchargeByRoute(const ApacBrokerCarrierInput& in) const;
    double rateBrokerageByAge(const ApacBrokerCarrierInput& in) const;
    double rateReserveByRoute(const ApacBrokerCarrierInput& in) const;
    double rateLevyForTerm(const ApacBrokerCarrierInput& in) const;
    double rateCommissionByClass(const ApacBrokerCarrierInput& in) const;
    double rateDiscountForPeril(const ApacBrokerCarrierInput& in) const;
    double rateBrokerageByRoute(const ApacBrokerCarrierInput& in) const;
    double rateSurchargeForTerm(const ApacBrokerCarrierInput& in) const;
    double rateBrokerage(const ApacBrokerCarrierInput& in) const;
    double rateCommissionForPeril(const ApacBrokerCarrierInput& in) const;
    std::vector<std::string> validate(const ApacBrokerCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
