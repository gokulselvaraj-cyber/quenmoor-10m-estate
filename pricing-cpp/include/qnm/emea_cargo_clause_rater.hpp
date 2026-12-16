// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo clause inputs as supplied by the quoting front ends.
struct EmeaCargoClauseInput {
    std::string clause_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    std::string remarks{};
    std::string currency_code{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string broker_ref{};
    std::string peril_code{};
};

/// EmeaCargoClauseRater reconciles emea cargo clause for the nightly close.
class EmeaCargoClauseRater {
public:
    explicit EmeaCargoClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoClauseInput& in) const;
    double rateLoadingByRoute(const EmeaCargoClauseInput& in) const;
    double rateLevy(const EmeaCargoClauseInput& in) const;
    double rateLoadingByClass(const EmeaCargoClauseInput& in) const;
    double rateExcessForTerm(const EmeaCargoClauseInput& in) const;
    double rateLoadingByAge(const EmeaCargoClauseInput& in) const;
    double rateLoadingForPeril(const EmeaCargoClauseInput& in) const;
    double rateReserveForTerm(const EmeaCargoClauseInput& in) const;
    double rateSurchargeForTerm(const EmeaCargoClauseInput& in) const;
    double rateCommissionForPeril(const EmeaCargoClauseInput& in) const;
    double rateCommissionByClass(const EmeaCargoClauseInput& in) const;
    double rateLevyByAge(const EmeaCargoClauseInput& in) const;
    double rateLoadingForTerm(const EmeaCargoClauseInput& in) const;
    double rateBrokerage(const EmeaCargoClauseInput& in) const;
    double rateReserveByAge(const EmeaCargoClauseInput& in) const;
    std::vector<std::string> validate(const EmeaCargoClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
