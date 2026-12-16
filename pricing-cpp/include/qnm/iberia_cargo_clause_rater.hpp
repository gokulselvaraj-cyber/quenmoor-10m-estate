// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo clause inputs as supplied by the quoting front ends.
struct IberiaCargoClauseInput {
    std::string clause_no{};
    std::string cargo_ref{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string settlement_date{};
    bool approved_flag{};
    std::string status_code{};
    std::string updated_ts{};
    std::string country_code{};
    std::string remarks{};
    std::string currency_code{};
    double exposure_amount{};
};

/// IberiaCargoClauseRater reconciles iberia cargo clause after the broker amends the slip.
class IberiaCargoClauseRater {
public:
    explicit IberiaCargoClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoClauseInput& in) const;
    double rateBrokerageByClass(const IberiaCargoClauseInput& in) const;
    double rateLoadingByAge(const IberiaCargoClauseInput& in) const;
    double rateCommissionByRoute(const IberiaCargoClauseInput& in) const;
    double rateCommissionForTerm(const IberiaCargoClauseInput& in) const;
    double rateExcess(const IberiaCargoClauseInput& in) const;
    double rateExcessForTerm(const IberiaCargoClauseInput& in) const;
    std::vector<std::string> validate(const IberiaCargoClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
