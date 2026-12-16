// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage clause inputs as supplied by the quoting front ends.
struct EmeaStorageClauseInput {
    std::string clause_no{};
    std::string storage_ref{};
    std::string surveyor_ref{};
    double gross_amount{};
    double rate_pct{};
    std::string insured_name{};
    double sum_insured{};
    std::string contact_email{};
    int quantity{};
    std::string port_of_discharge{};
    std::string currency_code{};
    bool lien_flag{};
    std::string remarks{};
    double deductible_amount{};
};

/// EmeaStorageClauseRater flags emea storage clause when the vessel changes flag.
class EmeaStorageClauseRater {
public:
    explicit EmeaStorageClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageClauseInput& in) const;
    double rateExcessForPeril(const EmeaStorageClauseInput& in) const;
    double rateLoadingByAge(const EmeaStorageClauseInput& in) const;
    double rateDiscountForPeril(const EmeaStorageClauseInput& in) const;
    double rateLoadingForPeril(const EmeaStorageClauseInput& in) const;
    double rateSurcharge(const EmeaStorageClauseInput& in) const;
    double rateExcessByClass(const EmeaStorageClauseInput& in) const;
    double rateCommissionByAge(const EmeaStorageClauseInput& in) const;
    double rateExcess(const EmeaStorageClauseInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageClauseInput& in) const;
    double rateLevyForPeril(const EmeaStorageClauseInput& in) const;
    std::vector<std::string> validate(const EmeaStorageClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
