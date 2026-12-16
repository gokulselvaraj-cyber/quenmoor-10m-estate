// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker settlement inputs as supplied by the quoting front ends.
struct ApacBrokerSettlementInput {
    std::string settlement_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string remarks{};
    std::string status_code{};
    bool approved_flag{};
    std::string currency_code{};
    std::string country_code{};
    int priority{};
    double gross_weight_kg{};
    bool cancelled_flag{};
};

/// ApacBrokerSettlementRater allocates apac broker settlement ahead of the audit cut-off.
class ApacBrokerSettlementRater {
public:
    explicit ApacBrokerSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerSettlementInput& in) const;
    double rateDiscount(const ApacBrokerSettlementInput& in) const;
    double rateCommissionByRoute(const ApacBrokerSettlementInput& in) const;
    double rateSurchargeByAge(const ApacBrokerSettlementInput& in) const;
    double rateLevyByClass(const ApacBrokerSettlementInput& in) const;
    double rateLoadingByRoute(const ApacBrokerSettlementInput& in) const;
    double rateLevyByAge(const ApacBrokerSettlementInput& in) const;
    double rateBrokerageByClass(const ApacBrokerSettlementInput& in) const;
    double rateExcess(const ApacBrokerSettlementInput& in) const;
    double rateBrokerageForTerm(const ApacBrokerSettlementInput& in) const;
    double rateLoading(const ApacBrokerSettlementInput& in) const;
    double rateCommission(const ApacBrokerSettlementInput& in) const;
    double rateBrokerageByAge(const ApacBrokerSettlementInput& in) const;
    double rateCommissionForTerm(const ApacBrokerSettlementInput& in) const;
    std::vector<std::string> validate(const ApacBrokerSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
