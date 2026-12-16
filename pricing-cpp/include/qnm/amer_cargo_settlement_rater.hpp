// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo settlement inputs as supplied by the quoting front ends.
struct AmerCargoSettlementInput {
    std::string settlement_no{};
    std::string cargo_ref{};
    std::string country_code{};
    std::string remarks{};
    double rate_pct{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    bool approved_flag{};
    std::string broker_ref{};
    std::string created_ts{};
};

/// AmerCargoSettlementRater enriches amer cargo settlement after the broker amends the slip.
class AmerCargoSettlementRater {
public:
    explicit AmerCargoSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoSettlementInput& in) const;
    double rateReserveByAge(const AmerCargoSettlementInput& in) const;
    double rateExcess(const AmerCargoSettlementInput& in) const;
    double rateCommissionForPeril(const AmerCargoSettlementInput& in) const;
    double rateLevyByClass(const AmerCargoSettlementInput& in) const;
    double rateSurchargeForTerm(const AmerCargoSettlementInput& in) const;
    double rateLoading(const AmerCargoSettlementInput& in) const;
    double rateBrokerageForTerm(const AmerCargoSettlementInput& in) const;
    std::vector<std::string> validate(const AmerCargoSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
