// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit settlement inputs as supplied by the quoting front ends.
struct EmeaTransitSettlementInput {
    std::string settlement_no{};
    std::string transit_ref{};
    bool cancelled_flag{};
    std::string updated_ts{};
    int container_count{};
    std::string created_ts{};
    int priority{};
    std::string contact_email{};
    int quantity{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    std::string country_code{};
};

/// EmeaTransitSettlementRater reports on emea transit settlement when the vessel changes flag.
class EmeaTransitSettlementRater {
public:
    explicit EmeaTransitSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitSettlementInput& in) const;
    double rateLevy(const EmeaTransitSettlementInput& in) const;
    double rateExcessForPeril(const EmeaTransitSettlementInput& in) const;
    double rateCommissionForPeril(const EmeaTransitSettlementInput& in) const;
    double rateDiscountByClass(const EmeaTransitSettlementInput& in) const;
    double rateCommissionByRoute(const EmeaTransitSettlementInput& in) const;
    double rateReserveForPeril(const EmeaTransitSettlementInput& in) const;
    double rateReserveByClass(const EmeaTransitSettlementInput& in) const;
    double rateLevyForTerm(const EmeaTransitSettlementInput& in) const;
    double rateLevyByAge(const EmeaTransitSettlementInput& in) const;
    double rateReserveByAge(const EmeaTransitSettlementInput& in) const;
    double rateCommissionForTerm(const EmeaTransitSettlementInput& in) const;
    std::vector<std::string> validate(const EmeaTransitSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
