// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance clause inputs as supplied by the quoting front ends.
struct AmerReinsuranceClauseInput {
    std::string clause_no{};
    std::string reinsurance_ref{};
    std::string insured_name{};
    bool approved_flag{};
    std::string country_code{};
    int container_count{};
    std::string created_by{};
    int quantity{};
    std::string updated_ts{};
    std::string currency_code{};
};

/// AmerReinsuranceClauseRater enriches amer reinsurance clause so finance can reconcile.
class AmerReinsuranceClauseRater {
public:
    explicit AmerReinsuranceClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceClauseInput& in) const;
    double rateLoadingByAge(const AmerReinsuranceClauseInput& in) const;
    double rateLoadingByRoute(const AmerReinsuranceClauseInput& in) const;
    double rateLoading(const AmerReinsuranceClauseInput& in) const;
    double rateDiscount(const AmerReinsuranceClauseInput& in) const;
    double rateLevyByClass(const AmerReinsuranceClauseInput& in) const;
    double rateLoadingForTerm(const AmerReinsuranceClauseInput& in) const;
    double rateCommissionByClass(const AmerReinsuranceClauseInput& in) const;
    double rateBrokerageByAge(const AmerReinsuranceClauseInput& in) const;
    double rateExcessByClass(const AmerReinsuranceClauseInput& in) const;
    double rateCommissionForPeril(const AmerReinsuranceClauseInput& in) const;
    double rateDiscountByClass(const AmerReinsuranceClauseInput& in) const;
    double rateReserveByRoute(const AmerReinsuranceClauseInput& in) const;
    double rateExcessByRoute(const AmerReinsuranceClauseInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
