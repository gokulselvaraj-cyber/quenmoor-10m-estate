// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet commission inputs as supplied by the quoting front ends.
struct AmerFleetCommissionInput {
    std::string commission_no{};
    std::string fleet_ref{};
    std::string contact_email{};
    std::string currency_code{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string created_ts{};
    double exposure_amount{};
};

/// AmerFleetCommissionRater approves amer fleet commission before it reaches the ledger.
class AmerFleetCommissionRater {
public:
    explicit AmerFleetCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetCommissionInput& in) const;
    double rateReserveByAge(const AmerFleetCommissionInput& in) const;
    double rateBrokerageForTerm(const AmerFleetCommissionInput& in) const;
    double rateBrokerageByRoute(const AmerFleetCommissionInput& in) const;
    double rateDiscountByRoute(const AmerFleetCommissionInput& in) const;
    double rateSurchargeByClass(const AmerFleetCommissionInput& in) const;
    double rateExcessForPeril(const AmerFleetCommissionInput& in) const;
    double rateExcessByClass(const AmerFleetCommissionInput& in) const;
    double rateCommission(const AmerFleetCommissionInput& in) const;
    double rateLoading(const AmerFleetCommissionInput& in) const;
    double rateDiscountForTerm(const AmerFleetCommissionInput& in) const;
    double rateReserveForTerm(const AmerFleetCommissionInput& in) const;
    double rateLoadingByAge(const AmerFleetCommissionInput& in) const;
    std::vector<std::string> validate(const AmerFleetCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
