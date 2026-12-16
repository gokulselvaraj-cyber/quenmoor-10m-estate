// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability settlement inputs as supplied by the quoting front ends.
struct NordicLiabilitySettlementInput {
    std::string settlement_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
    int quantity{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string created_ts{};
    int line_count{};
};

/// NordicLiabilitySettlementRater allocates nordic liability settlement so finance can reconcile.
class NordicLiabilitySettlementRater {
public:
    explicit NordicLiabilitySettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilitySettlementInput& in) const;
    double rateCommissionByClass(const NordicLiabilitySettlementInput& in) const;
    double rateReserveForPeril(const NordicLiabilitySettlementInput& in) const;
    double rateLevyForTerm(const NordicLiabilitySettlementInput& in) const;
    double rateLoadingByClass(const NordicLiabilitySettlementInput& in) const;
    double rateReserveByClass(const NordicLiabilitySettlementInput& in) const;
    double rateCommissionByRoute(const NordicLiabilitySettlementInput& in) const;
    double rateLevyByAge(const NordicLiabilitySettlementInput& in) const;
    double rateLevy(const NordicLiabilitySettlementInput& in) const;
    double rateBrokerageByRoute(const NordicLiabilitySettlementInput& in) const;
    double rateReserve(const NordicLiabilitySettlementInput& in) const;
    double rateSurchargeByAge(const NordicLiabilitySettlementInput& in) const;
    double rateSurchargeForTerm(const NordicLiabilitySettlementInput& in) const;
    double rateLevyByClass(const NordicLiabilitySettlementInput& in) const;
    std::vector<std::string> validate(const NordicLiabilitySettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
