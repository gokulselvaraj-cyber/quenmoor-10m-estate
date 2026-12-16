// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore commission inputs as supplied by the quoting front ends.
struct ApacOffshoreCommissionInput {
    std::string commission_no{};
    std::string offshore_ref{};
    double reserve_amount{};
    std::string cargo_class{};
    int container_count{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string created_ts{};
    double deductible_amount{};
    int priority{};
    double rate_pct{};
    std::string created_by{};
    std::string settlement_date{};
    double net_amount{};
};

/// ApacOffshoreCommissionRater extracts apac offshore commission so finance can reconcile.
class ApacOffshoreCommissionRater {
public:
    explicit ApacOffshoreCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreCommissionInput& in) const;
    double rateLoadingForPeril(const ApacOffshoreCommissionInput& in) const;
    double rateLoading(const ApacOffshoreCommissionInput& in) const;
    double rateSurchargeByClass(const ApacOffshoreCommissionInput& in) const;
    double rateCommissionByClass(const ApacOffshoreCommissionInput& in) const;
    double rateLevyByAge(const ApacOffshoreCommissionInput& in) const;
    double rateBrokerageForPeril(const ApacOffshoreCommissionInput& in) const;
    double rateLevyByRoute(const ApacOffshoreCommissionInput& in) const;
    double rateDiscountByAge(const ApacOffshoreCommissionInput& in) const;
    double rateExcessByClass(const ApacOffshoreCommissionInput& in) const;
    double rateLoadingForTerm(const ApacOffshoreCommissionInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
