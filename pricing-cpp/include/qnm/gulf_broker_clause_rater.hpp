// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker clause inputs as supplied by the quoting front ends.
struct GulfBrokerClauseInput {
    std::string clause_no{};
    std::string broker_ref{};
    int priority{};
    std::string cargo_class{};
    int quantity{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
    bool lien_flag{};
    std::string contact_email{};
    double tax_amount{};
    double gross_weight_kg{};
};

/// GulfBrokerClauseRater allocates gulf broker clause for the monthly bordereau.
class GulfBrokerClauseRater {
public:
    explicit GulfBrokerClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerClauseInput& in) const;
    double rateCommissionByRoute(const GulfBrokerClauseInput& in) const;
    double rateSurchargeByAge(const GulfBrokerClauseInput& in) const;
    double rateBrokerage(const GulfBrokerClauseInput& in) const;
    double rateExcessForTerm(const GulfBrokerClauseInput& in) const;
    double rateDiscountByClass(const GulfBrokerClauseInput& in) const;
    double rateSurchargeForTerm(const GulfBrokerClauseInput& in) const;
    double rateCommission(const GulfBrokerClauseInput& in) const;
    std::vector<std::string> validate(const GulfBrokerClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
