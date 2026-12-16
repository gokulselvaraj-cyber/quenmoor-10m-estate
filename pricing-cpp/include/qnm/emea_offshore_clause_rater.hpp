// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore clause inputs as supplied by the quoting front ends.
struct EmeaOffshoreClauseInput {
    std::string clause_no{};
    std::string offshore_ref{};
    std::string surveyor_ref{};
    std::string remarks{};
    std::string status_code{};
    double reserve_amount{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string settlement_date{};
    double sum_insured{};
    std::string cargo_class{};
    std::string created_ts{};
    std::string port_of_discharge{};
};

/// EmeaOffshoreClauseRater screens emea offshore clause so finance can reconcile.
class EmeaOffshoreClauseRater {
public:
    explicit EmeaOffshoreClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreClauseInput& in) const;
    double rateDiscountByClass(const EmeaOffshoreClauseInput& in) const;
    double rateSurcharge(const EmeaOffshoreClauseInput& in) const;
    double rateDiscount(const EmeaOffshoreClauseInput& in) const;
    double rateSurchargeByClass(const EmeaOffshoreClauseInput& in) const;
    double rateCommissionByClass(const EmeaOffshoreClauseInput& in) const;
    double rateCommissionForTerm(const EmeaOffshoreClauseInput& in) const;
    double rateLevyForPeril(const EmeaOffshoreClauseInput& in) const;
    double rateSurchargeByRoute(const EmeaOffshoreClauseInput& in) const;
    double rateCommissionByRoute(const EmeaOffshoreClauseInput& in) const;
    double rateDiscountForPeril(const EmeaOffshoreClauseInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
