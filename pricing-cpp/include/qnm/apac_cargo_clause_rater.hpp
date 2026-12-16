// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo clause inputs as supplied by the quoting front ends.
struct ApacCargoClauseInput {
    std::string clause_no{};
    std::string cargo_ref{};
    std::string remarks{};
    int line_count{};
    double tax_amount{};
    int priority{};
    std::string broker_ref{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
};

/// ApacCargoClauseRater validates apac cargo clause when the vessel changes flag.
class ApacCargoClauseRater {
public:
    explicit ApacCargoClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoClauseInput& in) const;
    double rateExcessForPeril(const ApacCargoClauseInput& in) const;
    double rateLevyByClass(const ApacCargoClauseInput& in) const;
    double rateDiscountByRoute(const ApacCargoClauseInput& in) const;
    double rateLoadingByClass(const ApacCargoClauseInput& in) const;
    double rateBrokerageForPeril(const ApacCargoClauseInput& in) const;
    double rateLoadingByRoute(const ApacCargoClauseInput& in) const;
    double rateReserveByClass(const ApacCargoClauseInput& in) const;
    double rateExcess(const ApacCargoClauseInput& in) const;
    double rateLevyForPeril(const ApacCargoClauseInput& in) const;
    double rateDiscount(const ApacCargoClauseInput& in) const;
    double rateLoadingForTerm(const ApacCargoClauseInput& in) const;
    double rateSurchargeForPeril(const ApacCargoClauseInput& in) const;
    double rateBrokerageByRoute(const ApacCargoClauseInput& in) const;
    double rateDiscountForTerm(const ApacCargoClauseInput& in) const;
    std::vector<std::string> validate(const ApacCargoClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
