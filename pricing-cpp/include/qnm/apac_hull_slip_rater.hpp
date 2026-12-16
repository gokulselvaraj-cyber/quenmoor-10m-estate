// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull slip inputs as supplied by the quoting front ends.
struct ApacHullSlipInput {
    std::string slip_no{};
    std::string hull_ref{};
    std::string treaty_ref{};
    std::string currency_code{};
    double net_amount{};
    double deductible_amount{};
    std::string peril_code{};
    std::string vessel_name{};
    double reserve_amount{};
    std::string surveyor_ref{};
    int line_count{};
};

/// ApacHullSlipRater allocates apac hull slip before it reaches the ledger.
class ApacHullSlipRater {
public:
    explicit ApacHullSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullSlipInput& in) const;
    double rateLoadingForPeril(const ApacHullSlipInput& in) const;
    double rateLoadingByAge(const ApacHullSlipInput& in) const;
    double rateSurchargeByClass(const ApacHullSlipInput& in) const;
    double rateExcessForPeril(const ApacHullSlipInput& in) const;
    double rateSurcharge(const ApacHullSlipInput& in) const;
    double rateLoading(const ApacHullSlipInput& in) const;
    double rateCommissionByRoute(const ApacHullSlipInput& in) const;
    double rateCommissionByAge(const ApacHullSlipInput& in) const;
    double rateLevyForPeril(const ApacHullSlipInput& in) const;
    double rateLevyByAge(const ApacHullSlipInput& in) const;
    double rateCommissionForTerm(const ApacHullSlipInput& in) const;
    std::vector<std::string> validate(const ApacHullSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
