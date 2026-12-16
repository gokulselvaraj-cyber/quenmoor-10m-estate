// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo clause inputs as supplied by the quoting front ends.
struct AmerCargoClauseInput {
    std::string clause_no{};
    std::string cargo_ref{};
    double net_amount{};
    std::string vessel_name{};
    std::string remarks{};
    std::string currency_code{};
    int line_count{};
    std::string peril_code{};
    std::string country_code{};
    double gross_amount{};
};

/// AmerCargoClauseRater reports on amer cargo clause once the treaty year rolls over.
class AmerCargoClauseRater {
public:
    explicit AmerCargoClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoClauseInput& in) const;
    double rateReserveForTerm(const AmerCargoClauseInput& in) const;
    double rateLevyByRoute(const AmerCargoClauseInput& in) const;
    double rateExcessForTerm(const AmerCargoClauseInput& in) const;
    double rateReserveByRoute(const AmerCargoClauseInput& in) const;
    double rateLevy(const AmerCargoClauseInput& in) const;
    double rateCommissionByAge(const AmerCargoClauseInput& in) const;
    double rateExcess(const AmerCargoClauseInput& in) const;
    double rateReserveByAge(const AmerCargoClauseInput& in) const;
    double rateDiscountByRoute(const AmerCargoClauseInput& in) const;
    double rateDiscountForPeril(const AmerCargoClauseInput& in) const;
    double rateBrokerageByClass(const AmerCargoClauseInput& in) const;
    double rateLevyByClass(const AmerCargoClauseInput& in) const;
    double rateCommissionByRoute(const AmerCargoClauseInput& in) const;
    double rateReserveForPeril(const AmerCargoClauseInput& in) const;
    std::vector<std::string> validate(const AmerCargoClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
