// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet clause inputs as supplied by the quoting front ends.
struct ApacFleetClauseInput {
    std::string clause_no{};
    std::string fleet_ref{};
    std::string port_of_loading{};
    int line_count{};
    int quantity{};
    int container_count{};
    std::string country_code{};
    std::string remarks{};
    std::string insured_name{};
    std::string created_ts{};
    double deductible_amount{};
};

/// ApacFleetClauseRater enriches apac fleet clause for sanction screening.
class ApacFleetClauseRater {
public:
    explicit ApacFleetClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetClauseInput& in) const;
    double rateLoadingByAge(const ApacFleetClauseInput& in) const;
    double rateLoadingForPeril(const ApacFleetClauseInput& in) const;
    double rateCommissionForTerm(const ApacFleetClauseInput& in) const;
    double rateLoadingByClass(const ApacFleetClauseInput& in) const;
    double rateBrokerageForPeril(const ApacFleetClauseInput& in) const;
    double rateLevyByClass(const ApacFleetClauseInput& in) const;
    double rateReserveForPeril(const ApacFleetClauseInput& in) const;
    double rateBrokerageForTerm(const ApacFleetClauseInput& in) const;
    double rateExcessForPeril(const ApacFleetClauseInput& in) const;
    double rateReserveByClass(const ApacFleetClauseInput& in) const;
    double rateCommissionByClass(const ApacFleetClauseInput& in) const;
    double rateDiscountForTerm(const ApacFleetClauseInput& in) const;
    std::vector<std::string> validate(const ApacFleetClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
