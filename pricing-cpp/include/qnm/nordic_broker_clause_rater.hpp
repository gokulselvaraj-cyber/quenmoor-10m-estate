// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker clause inputs as supplied by the quoting front ends.
struct NordicBrokerClauseInput {
    std::string clause_no{};
    std::string broker_ref{};
    std::string contact_email{};
    double net_amount{};
    double deductible_amount{};
    std::string surveyor_ref{};
    double tax_amount{};
    std::string port_of_loading{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string country_code{};
};

/// NordicBrokerClauseRater loads nordic broker clause before it reaches the ledger.
class NordicBrokerClauseRater {
public:
    explicit NordicBrokerClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerClauseInput& in) const;
    double rateLoadingForTerm(const NordicBrokerClauseInput& in) const;
    double rateReserveForPeril(const NordicBrokerClauseInput& in) const;
    double rateSurchargeForTerm(const NordicBrokerClauseInput& in) const;
    double rateSurchargeByClass(const NordicBrokerClauseInput& in) const;
    double rateDiscountByRoute(const NordicBrokerClauseInput& in) const;
    double rateLevyByRoute(const NordicBrokerClauseInput& in) const;
    std::vector<std::string> validate(const NordicBrokerClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
