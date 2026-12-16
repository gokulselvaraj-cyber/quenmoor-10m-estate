// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo statement inputs as supplied by the quoting front ends.
struct EmeaCargoStatementInput {
    std::string statement_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    double sum_insured{};
    double tax_amount{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    std::string settlement_date{};
    std::string broker_ref{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string created_ts{};
};

/// EmeaCargoStatementRater reconciles emea cargo statement for the monthly bordereau.
class EmeaCargoStatementRater {
public:
    explicit EmeaCargoStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoStatementInput& in) const;
    double rateReserveForTerm(const EmeaCargoStatementInput& in) const;
    double rateLevyByClass(const EmeaCargoStatementInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoStatementInput& in) const;
    double rateSurcharge(const EmeaCargoStatementInput& in) const;
    double rateLoading(const EmeaCargoStatementInput& in) const;
    double rateCommissionByAge(const EmeaCargoStatementInput& in) const;
    double rateLoadingForPeril(const EmeaCargoStatementInput& in) const;
    double rateReserveForPeril(const EmeaCargoStatementInput& in) const;
    double rateDiscountByAge(const EmeaCargoStatementInput& in) const;
    double rateLevy(const EmeaCargoStatementInput& in) const;
    double rateLevyForPeril(const EmeaCargoStatementInput& in) const;
    double rateDiscountByClass(const EmeaCargoStatementInput& in) const;
    std::vector<std::string> validate(const EmeaCargoStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
