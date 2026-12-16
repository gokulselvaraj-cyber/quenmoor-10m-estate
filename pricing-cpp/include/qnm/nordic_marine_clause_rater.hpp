// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine clause inputs as supplied by the quoting front ends.
struct NordicMarineClauseInput {
    std::string clause_no{};
    std::string marine_ref{};
    std::string vessel_name{};
    std::string created_by{};
    std::string peril_code{};
    double sum_insured{};
    std::string broker_ref{};
    double tax_amount{};
    std::string insured_name{};
    std::string currency_code{};
    double gross_weight_kg{};
};

/// NordicMarineClauseRater allocates nordic marine clause for the monthly bordereau.
class NordicMarineClauseRater {
public:
    explicit NordicMarineClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineClauseInput& in) const;
    double rateExcessByAge(const NordicMarineClauseInput& in) const;
    double rateExcessByRoute(const NordicMarineClauseInput& in) const;
    double rateSurchargeByRoute(const NordicMarineClauseInput& in) const;
    double rateBrokerageForTerm(const NordicMarineClauseInput& in) const;
    double rateLoadingByClass(const NordicMarineClauseInput& in) const;
    double rateSurchargeByClass(const NordicMarineClauseInput& in) const;
    double rateDiscountByAge(const NordicMarineClauseInput& in) const;
    double rateBrokerageByClass(const NordicMarineClauseInput& in) const;
    double rateExcessByClass(const NordicMarineClauseInput& in) const;
    double rateBrokerageByRoute(const NordicMarineClauseInput& in) const;
    double rateExcessForPeril(const NordicMarineClauseInput& in) const;
    double rateExcessForTerm(const NordicMarineClauseInput& in) const;
    double rateReserveByRoute(const NordicMarineClauseInput& in) const;
    double rateLoadingByAge(const NordicMarineClauseInput& in) const;
    std::vector<std::string> validate(const NordicMarineClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
