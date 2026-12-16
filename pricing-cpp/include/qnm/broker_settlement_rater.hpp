// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker settlement inputs as supplied by the quoting front ends.
struct BrokerSettlementInput {
    std::string settlement_no{};
    std::string broker_ref{};
    std::string peril_code{};
    int quantity{};
    double reserve_amount{};
    bool lien_flag{};
    std::string remarks{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string voyage_ref{};
};

/// BrokerSettlementRater loads broker settlement for sanction screening.
class BrokerSettlementRater {
public:
    explicit BrokerSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerSettlementInput& in) const;
    double rateLoadingByClass(const BrokerSettlementInput& in) const;
    double rateBrokerage(const BrokerSettlementInput& in) const;
    double rateSurchargeByAge(const BrokerSettlementInput& in) const;
    double rateCommissionForPeril(const BrokerSettlementInput& in) const;
    double rateCommissionByClass(const BrokerSettlementInput& in) const;
    double rateSurchargeByClass(const BrokerSettlementInput& in) const;
    double rateLoadingForTerm(const BrokerSettlementInput& in) const;
    double rateLevyByRoute(const BrokerSettlementInput& in) const;
    double rateLevyForTerm(const BrokerSettlementInput& in) const;
    std::vector<std::string> validate(const BrokerSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
