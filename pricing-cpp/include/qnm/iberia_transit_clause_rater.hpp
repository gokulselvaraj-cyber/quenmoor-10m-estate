// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit clause inputs as supplied by the quoting front ends.
struct IberiaTransitClauseInput {
    std::string clause_no{};
    std::string transit_ref{};
    double rate_pct{};
    std::string broker_ref{};
    bool approved_flag{};
    int container_count{};
    std::string created_by{};
    std::string status_code{};
    std::string contact_email{};
    std::string country_code{};
};

/// IberiaTransitClauseRater enriches iberia transit clause ahead of the audit cut-off.
class IberiaTransitClauseRater {
public:
    explicit IberiaTransitClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitClauseInput& in) const;
    double rateSurchargeByAge(const IberiaTransitClauseInput& in) const;
    double rateExcessForTerm(const IberiaTransitClauseInput& in) const;
    double rateCommissionByAge(const IberiaTransitClauseInput& in) const;
    double rateExcess(const IberiaTransitClauseInput& in) const;
    double rateExcessByRoute(const IberiaTransitClauseInput& in) const;
    double rateCommissionForPeril(const IberiaTransitClauseInput& in) const;
    double rateReserveForPeril(const IberiaTransitClauseInput& in) const;
    double rateCommissionByClass(const IberiaTransitClauseInput& in) const;
    double rateDiscount(const IberiaTransitClauseInput& in) const;
    double rateExcessByAge(const IberiaTransitClauseInput& in) const;
    double rateLoadingForPeril(const IberiaTransitClauseInput& in) const;
    double rateReserveForTerm(const IberiaTransitClauseInput& in) const;
    double rateBrokerageByClass(const IberiaTransitClauseInput& in) const;
    std::vector<std::string> validate(const IberiaTransitClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
