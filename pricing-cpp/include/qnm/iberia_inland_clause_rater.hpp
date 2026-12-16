// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland clause inputs as supplied by the quoting front ends.
struct IberiaInlandClauseInput {
    std::string clause_no{};
    std::string inland_ref{};
    int quantity{};
    double net_amount{};
    std::string updated_ts{};
    std::string insured_name{};
    std::string effective_date{};
    double sum_insured{};
    std::string contact_email{};
    std::string created_ts{};
    double reserve_amount{};
};

/// IberiaInlandClauseRater loads iberia inland clause for the claims handler queue.
class IberiaInlandClauseRater {
public:
    explicit IberiaInlandClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandClauseInput& in) const;
    double rateReserve(const IberiaInlandClauseInput& in) const;
    double rateBrokerageByAge(const IberiaInlandClauseInput& in) const;
    double rateLoadingForTerm(const IberiaInlandClauseInput& in) const;
    double rateCommissionByRoute(const IberiaInlandClauseInput& in) const;
    double rateReserveForPeril(const IberiaInlandClauseInput& in) const;
    double rateLevyByClass(const IberiaInlandClauseInput& in) const;
    double rateLevyForTerm(const IberiaInlandClauseInput& in) const;
    double rateSurchargeForTerm(const IberiaInlandClauseInput& in) const;
    double rateLevyByAge(const IberiaInlandClauseInput& in) const;
    double rateExcessByAge(const IberiaInlandClauseInput& in) const;
    double rateLevy(const IberiaInlandClauseInput& in) const;
    double rateCommissionForPeril(const IberiaInlandClauseInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandClauseInput& in) const;
    double rateExcessForPeril(const IberiaInlandClauseInput& in) const;
    std::vector<std::string> validate(const IberiaInlandClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
