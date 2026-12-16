// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore settlement inputs as supplied by the quoting front ends.
struct NordicOffshoreSettlementInput {
    std::string settlement_no{};
    std::string offshore_ref{};
    std::string created_ts{};
    std::string treaty_ref{};
    std::string contact_email{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    int quantity{};
};

/// NordicOffshoreSettlementRater screens nordic offshore settlement before it reaches the ledger.
class NordicOffshoreSettlementRater {
public:
    explicit NordicOffshoreSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreSettlementInput& in) const;
    double rateDiscountForTerm(const NordicOffshoreSettlementInput& in) const;
    double rateLevyByRoute(const NordicOffshoreSettlementInput& in) const;
    double rateSurchargeForPeril(const NordicOffshoreSettlementInput& in) const;
    double rateExcessByClass(const NordicOffshoreSettlementInput& in) const;
    double rateReserve(const NordicOffshoreSettlementInput& in) const;
    double rateCommission(const NordicOffshoreSettlementInput& in) const;
    double rateSurchargeByAge(const NordicOffshoreSettlementInput& in) const;
    double rateLoadingForTerm(const NordicOffshoreSettlementInput& in) const;
    double rateReserveForTerm(const NordicOffshoreSettlementInput& in) const;
    double rateReserveByRoute(const NordicOffshoreSettlementInput& in) const;
    double rateLevyByAge(const NordicOffshoreSettlementInput& in) const;
    double rateCommissionByRoute(const NordicOffshoreSettlementInput& in) const;
    double rateLevyForPeril(const NordicOffshoreSettlementInput& in) const;
    double rateDiscountForPeril(const NordicOffshoreSettlementInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
