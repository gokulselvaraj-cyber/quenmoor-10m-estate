// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker settlement inputs as supplied by the quoting front ends.
struct EmeaBrokerSettlementInput {
    std::string settlement_no{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string contact_email{};
    double sum_insured{};
    int container_count{};
    std::string vessel_name{};
    int priority{};
    double deductible_amount{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string cargo_class{};
    std::string country_code{};
    std::string remarks{};
};

/// EmeaBrokerSettlementRater allocates emea broker settlement before it reaches the ledger.
class EmeaBrokerSettlementRater {
public:
    explicit EmeaBrokerSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerSettlementInput& in) const;
    double rateReserveByClass(const EmeaBrokerSettlementInput& in) const;
    double rateReserveByAge(const EmeaBrokerSettlementInput& in) const;
    double rateExcess(const EmeaBrokerSettlementInput& in) const;
    double rateSurcharge(const EmeaBrokerSettlementInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerSettlementInput& in) const;
    double rateBrokerageByRoute(const EmeaBrokerSettlementInput& in) const;
    double rateSurchargeForTerm(const EmeaBrokerSettlementInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerSettlementInput& in) const;
    double rateLevyByAge(const EmeaBrokerSettlementInput& in) const;
    double rateExcessForPeril(const EmeaBrokerSettlementInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
