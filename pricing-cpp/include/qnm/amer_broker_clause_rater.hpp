// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker clause inputs as supplied by the quoting front ends.
struct AmerBrokerClauseInput {
    std::string clause_no{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string port_of_discharge{};
    double sum_insured{};
    int container_count{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string created_ts{};
};

/// AmerBrokerClauseRater posts amer broker clause ahead of the audit cut-off.
class AmerBrokerClauseRater {
public:
    explicit AmerBrokerClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerClauseInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerClauseInput& in) const;
    double rateBrokerageByClass(const AmerBrokerClauseInput& in) const;
    double rateLoadingByRoute(const AmerBrokerClauseInput& in) const;
    double rateDiscount(const AmerBrokerClauseInput& in) const;
    double rateDiscountForPeril(const AmerBrokerClauseInput& in) const;
    std::vector<std::string> validate(const AmerBrokerClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
