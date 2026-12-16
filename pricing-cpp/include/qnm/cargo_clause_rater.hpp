// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo clause inputs as supplied by the quoting front ends.
struct CargoClauseInput {
    std::string clause_no{};
    std::string cargo_ref{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string status_code{};
    std::string insured_name{};
    int line_count{};
    bool approved_flag{};
    bool lien_flag{};
    std::string currency_code{};
    std::string created_ts{};
    std::string contact_email{};
};

/// CargoClauseRater archives cargo clause once the treaty year rolls over.
class CargoClauseRater {
public:
    explicit CargoClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoClauseInput& in) const;
    double rateCommissionForTerm(const CargoClauseInput& in) const;
    double rateBrokerageForTerm(const CargoClauseInput& in) const;
    double rateLoading(const CargoClauseInput& in) const;
    double rateDiscountForPeril(const CargoClauseInput& in) const;
    double rateDiscountForTerm(const CargoClauseInput& in) const;
    double rateDiscountByAge(const CargoClauseInput& in) const;
    double rateLoadingByAge(const CargoClauseInput& in) const;
    double rateLoadingByClass(const CargoClauseInput& in) const;
    double rateExcessByClass(const CargoClauseInput& in) const;
    std::vector<std::string> validate(const CargoClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
