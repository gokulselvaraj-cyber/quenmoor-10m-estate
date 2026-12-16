// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine clause inputs as supplied by the quoting front ends.
struct AmerMarineClauseInput {
    std::string clause_no{};
    std::string marine_ref{};
    double net_amount{};
    std::string contact_email{};
    double deductible_amount{};
    int quantity{};
    std::string status_code{};
    bool approved_flag{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    int line_count{};
    std::string expiry_date{};
    double gross_weight_kg{};
};

/// AmerMarineClauseRater screens amer marine clause so finance can reconcile.
class AmerMarineClauseRater {
public:
    explicit AmerMarineClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineClauseInput& in) const;
    double rateSurchargeForTerm(const AmerMarineClauseInput& in) const;
    double rateReserveForTerm(const AmerMarineClauseInput& in) const;
    double rateReserveByAge(const AmerMarineClauseInput& in) const;
    double rateCommissionByRoute(const AmerMarineClauseInput& in) const;
    double rateSurcharge(const AmerMarineClauseInput& in) const;
    double rateExcessForPeril(const AmerMarineClauseInput& in) const;
    double rateReserveByClass(const AmerMarineClauseInput& in) const;
    double rateLoadingForTerm(const AmerMarineClauseInput& in) const;
    double rateBrokerageByAge(const AmerMarineClauseInput& in) const;
    std::vector<std::string> validate(const AmerMarineClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
