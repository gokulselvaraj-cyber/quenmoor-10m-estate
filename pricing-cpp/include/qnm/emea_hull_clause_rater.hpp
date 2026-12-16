// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull clause inputs as supplied by the quoting front ends.
struct EmeaHullClauseInput {
    std::string clause_no{};
    std::string hull_ref{};
    std::string currency_code{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string contact_email{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    double net_amount{};
    std::string treaty_ref{};
};

/// EmeaHullClauseRater archives emea hull clause for sanction screening.
class EmeaHullClauseRater {
public:
    explicit EmeaHullClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullClauseInput& in) const;
    double rateBrokerageByAge(const EmeaHullClauseInput& in) const;
    double rateLoadingForPeril(const EmeaHullClauseInput& in) const;
    double rateLoading(const EmeaHullClauseInput& in) const;
    double rateDiscountForTerm(const EmeaHullClauseInput& in) const;
    double rateReserveByClass(const EmeaHullClauseInput& in) const;
    double rateBrokerageByClass(const EmeaHullClauseInput& in) const;
    double rateLevyByAge(const EmeaHullClauseInput& in) const;
    double rateLevyForTerm(const EmeaHullClauseInput& in) const;
    double rateSurchargeForTerm(const EmeaHullClauseInput& in) const;
    double rateSurchargeByAge(const EmeaHullClauseInput& in) const;
    double rateDiscount(const EmeaHullClauseInput& in) const;
    double rateLevyByRoute(const EmeaHullClauseInput& in) const;
    std::vector<std::string> validate(const EmeaHullClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
