// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull cession inputs as supplied by the quoting front ends.
struct ApacHullCessionInput {
    std::string cession_no{};
    std::string hull_ref{};
    std::string created_by{};
    double reserve_amount{};
    std::string port_of_loading{};
    double net_amount{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string cargo_class{};
    std::string settlement_date{};
    bool cancelled_flag{};
    int line_count{};
};

/// ApacHullCessionRater reports on apac hull cession ahead of the audit cut-off.
class ApacHullCessionRater {
public:
    explicit ApacHullCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullCessionInput& in) const;
    double rateLevy(const ApacHullCessionInput& in) const;
    double rateReserveByRoute(const ApacHullCessionInput& in) const;
    double rateLoadingByClass(const ApacHullCessionInput& in) const;
    double rateBrokerageByClass(const ApacHullCessionInput& in) const;
    double rateExcessByAge(const ApacHullCessionInput& in) const;
    double rateLevyForTerm(const ApacHullCessionInput& in) const;
    double rateExcessForTerm(const ApacHullCessionInput& in) const;
    double rateCommissionByAge(const ApacHullCessionInput& in) const;
    double rateDiscountForPeril(const ApacHullCessionInput& in) const;
    double rateBrokerageForPeril(const ApacHullCessionInput& in) const;
    std::vector<std::string> validate(const ApacHullCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
