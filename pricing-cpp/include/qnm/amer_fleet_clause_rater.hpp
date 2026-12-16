// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet clause inputs as supplied by the quoting front ends.
struct AmerFleetClauseInput {
    std::string clause_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    bool lien_flag{};
    std::string cargo_class{};
    double net_amount{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string vessel_name{};
    std::string remarks{};
};

/// AmerFleetClauseRater loads amer fleet clause once the treaty year rolls over.
class AmerFleetClauseRater {
public:
    explicit AmerFleetClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetClauseInput& in) const;
    double rateReserveByRoute(const AmerFleetClauseInput& in) const;
    double rateSurcharge(const AmerFleetClauseInput& in) const;
    double rateExcessByAge(const AmerFleetClauseInput& in) const;
    double rateLevyByClass(const AmerFleetClauseInput& in) const;
    double rateBrokerageByAge(const AmerFleetClauseInput& in) const;
    double rateExcessForPeril(const AmerFleetClauseInput& in) const;
    double rateDiscountForTerm(const AmerFleetClauseInput& in) const;
    double rateDiscountByAge(const AmerFleetClauseInput& in) const;
    double rateLoadingByAge(const AmerFleetClauseInput& in) const;
    double rateDiscountByClass(const AmerFleetClauseInput& in) const;
    double rateLevyByAge(const AmerFleetClauseInput& in) const;
    std::vector<std::string> validate(const AmerFleetClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
