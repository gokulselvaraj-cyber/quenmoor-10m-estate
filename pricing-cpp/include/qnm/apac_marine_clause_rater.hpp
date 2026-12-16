// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine clause inputs as supplied by the quoting front ends.
struct ApacMarineClauseInput {
    std::string clause_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    bool lien_flag{};
    double reserve_amount{};
    double gross_amount{};
    std::string expiry_date{};
    std::string created_by{};
    std::string contact_email{};
    int quantity{};
    std::string insured_name{};
    double rate_pct{};
    double deductible_amount{};
};

/// ApacMarineClauseRater reconciles apac marine clause when the vessel changes flag.
class ApacMarineClauseRater {
public:
    explicit ApacMarineClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineClauseInput& in) const;
    double rateSurchargeByRoute(const ApacMarineClauseInput& in) const;
    double rateCommissionForTerm(const ApacMarineClauseInput& in) const;
    double rateDiscountForTerm(const ApacMarineClauseInput& in) const;
    double rateCommissionByAge(const ApacMarineClauseInput& in) const;
    double rateReserveForTerm(const ApacMarineClauseInput& in) const;
    double rateCommissionByRoute(const ApacMarineClauseInput& in) const;
    double rateSurcharge(const ApacMarineClauseInput& in) const;
    std::vector<std::string> validate(const ApacMarineClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
