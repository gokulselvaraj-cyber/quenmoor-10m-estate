// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker settlement inputs as supplied by the quoting front ends.
struct GulfBrokerSettlementInput {
    std::string settlement_no{};
    std::string broker_ref{};
    std::string remarks{};
    double tax_amount{};
    int line_count{};
    std::string currency_code{};
    bool lien_flag{};
    double deductible_amount{};
    std::string port_of_discharge{};
};

/// GulfBrokerSettlementRater flags gulf broker settlement for the claims handler queue.
class GulfBrokerSettlementRater {
public:
    explicit GulfBrokerSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerSettlementInput& in) const;
    double rateBrokerage(const GulfBrokerSettlementInput& in) const;
    double rateLevy(const GulfBrokerSettlementInput& in) const;
    double rateDiscount(const GulfBrokerSettlementInput& in) const;
    double rateLoadingByRoute(const GulfBrokerSettlementInput& in) const;
    double rateReserve(const GulfBrokerSettlementInput& in) const;
    double rateDiscountForPeril(const GulfBrokerSettlementInput& in) const;
    double rateSurchargeByRoute(const GulfBrokerSettlementInput& in) const;
    double rateSurchargeByClass(const GulfBrokerSettlementInput& in) const;
    double rateLevyByAge(const GulfBrokerSettlementInput& in) const;
    double rateLoadingByClass(const GulfBrokerSettlementInput& in) const;
    double rateDiscountForTerm(const GulfBrokerSettlementInput& in) const;
    std::vector<std::string> validate(const GulfBrokerSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
