// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore settlement inputs as supplied by the quoting front ends.
struct EmeaOffshoreSettlementInput {
    std::string settlement_no{};
    std::string offshore_ref{};
    int container_count{};
    std::string remarks{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
};

/// EmeaOffshoreSettlementRater validates emea offshore settlement after the broker amends the slip.
class EmeaOffshoreSettlementRater {
public:
    explicit EmeaOffshoreSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreSettlementInput& in) const;
    double rateExcessByAge(const EmeaOffshoreSettlementInput& in) const;
    double rateSurchargeByAge(const EmeaOffshoreSettlementInput& in) const;
    double rateBrokerageForPeril(const EmeaOffshoreSettlementInput& in) const;
    double rateDiscountByAge(const EmeaOffshoreSettlementInput& in) const;
    double rateReserveByAge(const EmeaOffshoreSettlementInput& in) const;
    double rateBrokerage(const EmeaOffshoreSettlementInput& in) const;
    double rateLevyByAge(const EmeaOffshoreSettlementInput& in) const;
    double rateLoadingForTerm(const EmeaOffshoreSettlementInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
