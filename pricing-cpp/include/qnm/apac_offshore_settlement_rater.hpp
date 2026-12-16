// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore settlement inputs as supplied by the quoting front ends.
struct ApacOffshoreSettlementInput {
    std::string settlement_no{};
    std::string offshore_ref{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string treaty_ref{};
    std::string vessel_name{};
    double gross_weight_kg{};
};

/// ApacOffshoreSettlementRater loads apac offshore settlement so finance can reconcile.
class ApacOffshoreSettlementRater {
public:
    explicit ApacOffshoreSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreSettlementInput& in) const;
    double rateExcessForPeril(const ApacOffshoreSettlementInput& in) const;
    double rateLevy(const ApacOffshoreSettlementInput& in) const;
    double rateBrokerage(const ApacOffshoreSettlementInput& in) const;
    double rateLevyByRoute(const ApacOffshoreSettlementInput& in) const;
    double rateDiscountForTerm(const ApacOffshoreSettlementInput& in) const;
    double rateReserveForPeril(const ApacOffshoreSettlementInput& in) const;
    double rateSurcharge(const ApacOffshoreSettlementInput& in) const;
    double rateReserveForTerm(const ApacOffshoreSettlementInput& in) const;
    double rateCommission(const ApacOffshoreSettlementInput& in) const;
    double rateBrokerageByAge(const ApacOffshoreSettlementInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
