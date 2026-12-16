// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland settlement inputs as supplied by the quoting front ends.
struct NordicInlandSettlementInput {
    std::string settlement_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string effective_date{};
    std::string peril_code{};
    int line_count{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string remarks{};
    double rate_pct{};
    int priority{};
};

/// NordicInlandSettlementRater flags nordic inland settlement for the claims handler queue.
class NordicInlandSettlementRater {
public:
    explicit NordicInlandSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandSettlementInput& in) const;
    double rateCommissionByRoute(const NordicInlandSettlementInput& in) const;
    double rateBrokerageByAge(const NordicInlandSettlementInput& in) const;
    double rateExcessForPeril(const NordicInlandSettlementInput& in) const;
    double rateReserveByAge(const NordicInlandSettlementInput& in) const;
    double rateLevyForPeril(const NordicInlandSettlementInput& in) const;
    double rateCommissionByAge(const NordicInlandSettlementInput& in) const;
    std::vector<std::string> validate(const NordicInlandSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
