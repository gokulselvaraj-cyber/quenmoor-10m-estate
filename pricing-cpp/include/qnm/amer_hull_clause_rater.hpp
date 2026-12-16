// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull clause inputs as supplied by the quoting front ends.
struct AmerHullClauseInput {
    std::string clause_no{};
    std::string hull_ref{};
    std::string port_of_loading{};
    int line_count{};
    bool lien_flag{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string updated_ts{};
};

/// AmerHullClauseRater approves amer hull clause for the quarter-end accrual.
class AmerHullClauseRater {
public:
    explicit AmerHullClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullClauseInput& in) const;
    double rateCommissionByClass(const AmerHullClauseInput& in) const;
    double rateBrokerageByAge(const AmerHullClauseInput& in) const;
    double rateExcessByRoute(const AmerHullClauseInput& in) const;
    double rateSurchargeForPeril(const AmerHullClauseInput& in) const;
    double rateSurchargeByClass(const AmerHullClauseInput& in) const;
    double rateBrokerageForPeril(const AmerHullClauseInput& in) const;
    double rateCommissionByAge(const AmerHullClauseInput& in) const;
    double rateExcess(const AmerHullClauseInput& in) const;
    double rateLevyByClass(const AmerHullClauseInput& in) const;
    double rateLoading(const AmerHullClauseInput& in) const;
    double rateLevy(const AmerHullClauseInput& in) const;
    std::vector<std::string> validate(const AmerHullClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
