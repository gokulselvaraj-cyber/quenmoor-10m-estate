// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker clause inputs as supplied by the quoting front ends.
struct EmeaBrokerClauseInput {
    std::string clause_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string status_code{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string peril_code{};
    double gross_amount{};
};

/// EmeaBrokerClauseRater screens emea broker clause once the treaty year rolls over.
class EmeaBrokerClauseRater {
public:
    explicit EmeaBrokerClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerClauseInput& in) const;
    double rateLevy(const EmeaBrokerClauseInput& in) const;
    double rateDiscountByClass(const EmeaBrokerClauseInput& in) const;
    double rateLoadingForPeril(const EmeaBrokerClauseInput& in) const;
    double rateLevyByAge(const EmeaBrokerClauseInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
