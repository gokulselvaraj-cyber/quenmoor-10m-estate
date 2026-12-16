// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull settlement inputs as supplied by the quoting front ends.
struct ApacHullSettlementInput {
    std::string settlement_no{};
    std::string hull_ref{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string country_code{};
    std::string settlement_date{};
    double gross_amount{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    std::string status_code{};
    int priority{};
    std::string remarks{};
    std::string currency_code{};
};

/// ApacHullSettlementRater reports on apac hull settlement when the vessel changes flag.
class ApacHullSettlementRater {
public:
    explicit ApacHullSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullSettlementInput& in) const;
    double rateReserveByAge(const ApacHullSettlementInput& in) const;
    double rateCommissionByClass(const ApacHullSettlementInput& in) const;
    double rateLoadingByClass(const ApacHullSettlementInput& in) const;
    double rateBrokerage(const ApacHullSettlementInput& in) const;
    double rateLoadingByRoute(const ApacHullSettlementInput& in) const;
    double rateCommission(const ApacHullSettlementInput& in) const;
    double rateCommissionForTerm(const ApacHullSettlementInput& in) const;
    double rateLevy(const ApacHullSettlementInput& in) const;
    double rateReserveForTerm(const ApacHullSettlementInput& in) const;
    double rateExcessForPeril(const ApacHullSettlementInput& in) const;
    double rateLevyByRoute(const ApacHullSettlementInput& in) const;
    double rateExcess(const ApacHullSettlementInput& in) const;
    double rateDiscountByClass(const ApacHullSettlementInput& in) const;
    std::vector<std::string> validate(const ApacHullSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
