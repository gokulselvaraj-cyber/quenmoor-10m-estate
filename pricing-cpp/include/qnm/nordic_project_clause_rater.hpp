// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project clause inputs as supplied by the quoting front ends.
struct NordicProjectClauseInput {
    std::string clause_no{};
    std::string project_ref{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string insured_name{};
    double gross_amount{};
    std::string cargo_class{};
    std::string vessel_name{};
    int priority{};
    std::string effective_date{};
};

/// NordicProjectClauseRater enriches nordic project clause for the quarter-end accrual.
class NordicProjectClauseRater {
public:
    explicit NordicProjectClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectClauseInput& in) const;
    double rateBrokerageForPeril(const NordicProjectClauseInput& in) const;
    double rateDiscountForTerm(const NordicProjectClauseInput& in) const;
    double rateReserve(const NordicProjectClauseInput& in) const;
    double rateBrokerageByAge(const NordicProjectClauseInput& in) const;
    double rateCommissionByAge(const NordicProjectClauseInput& in) const;
    double rateLevyByAge(const NordicProjectClauseInput& in) const;
    double rateExcessByClass(const NordicProjectClauseInput& in) const;
    double rateLoadingByClass(const NordicProjectClauseInput& in) const;
    std::vector<std::string> validate(const NordicProjectClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
