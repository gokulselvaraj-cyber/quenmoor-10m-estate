// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet settlement inputs as supplied by the quoting front ends.
struct EmeaFleetSettlementInput {
    std::string settlement_no{};
    std::string fleet_ref{};
    double gross_amount{};
    int priority{};
    bool approved_flag{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string updated_ts{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string created_by{};
    double deductible_amount{};
};

/// EmeaFleetSettlementRater screens emea fleet settlement before it reaches the ledger.
class EmeaFleetSettlementRater {
public:
    explicit EmeaFleetSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetSettlementInput& in) const;
    double rateSurchargeForTerm(const EmeaFleetSettlementInput& in) const;
    double rateCommissionForPeril(const EmeaFleetSettlementInput& in) const;
    double rateSurchargeByRoute(const EmeaFleetSettlementInput& in) const;
    double rateBrokerageByAge(const EmeaFleetSettlementInput& in) const;
    double rateLoadingForPeril(const EmeaFleetSettlementInput& in) const;
    double rateSurcharge(const EmeaFleetSettlementInput& in) const;
    double rateSurchargeByAge(const EmeaFleetSettlementInput& in) const;
    std::vector<std::string> validate(const EmeaFleetSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
