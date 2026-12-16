// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker settlement inputs as supplied by the quoting front ends.
struct AmerBrokerSettlementInput {
    std::string settlement_no{};
    std::string broker_ref{};
    std::string status_code{};
    std::string country_code{};
    double reserve_amount{};
    double deductible_amount{};
    std::string currency_code{};
    std::string created_by{};
    double gross_amount{};
    std::string expiry_date{};
};

/// AmerBrokerSettlementRater screens amer broker settlement once the treaty year rolls over.
class AmerBrokerSettlementRater {
public:
    explicit AmerBrokerSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerSettlementInput& in) const;
    double rateExcessForTerm(const AmerBrokerSettlementInput& in) const;
    double rateReserveForPeril(const AmerBrokerSettlementInput& in) const;
    double rateLevyForTerm(const AmerBrokerSettlementInput& in) const;
    double rateReserveByRoute(const AmerBrokerSettlementInput& in) const;
    double rateBrokerageForPeril(const AmerBrokerSettlementInput& in) const;
    double rateBrokerage(const AmerBrokerSettlementInput& in) const;
    double rateBrokerageByClass(const AmerBrokerSettlementInput& in) const;
    std::vector<std::string> validate(const AmerBrokerSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
