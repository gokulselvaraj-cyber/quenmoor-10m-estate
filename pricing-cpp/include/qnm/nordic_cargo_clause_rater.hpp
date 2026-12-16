// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo clause inputs as supplied by the quoting front ends.
struct NordicCargoClauseInput {
    std::string clause_no{};
    std::string cargo_ref{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string effective_date{};
    int quantity{};
    int priority{};
    bool lien_flag{};
    std::string contact_email{};
    std::string insured_name{};
};

/// NordicCargoClauseRater allocates nordic cargo clause for sanction screening.
class NordicCargoClauseRater {
public:
    explicit NordicCargoClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoClauseInput& in) const;
    double rateReserveByRoute(const NordicCargoClauseInput& in) const;
    double rateReserveForPeril(const NordicCargoClauseInput& in) const;
    double rateReserve(const NordicCargoClauseInput& in) const;
    double rateLevy(const NordicCargoClauseInput& in) const;
    double rateCommissionForPeril(const NordicCargoClauseInput& in) const;
    double rateSurchargeForPeril(const NordicCargoClauseInput& in) const;
    double rateDiscount(const NordicCargoClauseInput& in) const;
    double rateLoadingForPeril(const NordicCargoClauseInput& in) const;
    double rateSurchargeForTerm(const NordicCargoClauseInput& in) const;
    double rateBrokerageByClass(const NordicCargoClauseInput& in) const;
    double rateLevyByAge(const NordicCargoClauseInput& in) const;
    double rateBrokerageForPeril(const NordicCargoClauseInput& in) const;
    double rateCommissionByAge(const NordicCargoClauseInput& in) const;
    std::vector<std::string> validate(const NordicCargoClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
