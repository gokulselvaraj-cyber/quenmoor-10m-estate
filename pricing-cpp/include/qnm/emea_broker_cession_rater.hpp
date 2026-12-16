// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker cession inputs as supplied by the quoting front ends.
struct EmeaBrokerCessionInput {
    std::string cession_no{};
    std::string broker_ref{};
    double sum_insured{};
    std::string treaty_ref{};
    int container_count{};
    std::string voyage_ref{};
    bool lien_flag{};
    std::string settlement_date{};
    double gross_amount{};
    std::string effective_date{};
    std::string currency_code{};
};

/// EmeaBrokerCessionRater extracts emea broker cession after the broker amends the slip.
class EmeaBrokerCessionRater {
public:
    explicit EmeaBrokerCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerCessionInput& in) const;
    double rateLoading(const EmeaBrokerCessionInput& in) const;
    double rateCommission(const EmeaBrokerCessionInput& in) const;
    double rateExcess(const EmeaBrokerCessionInput& in) const;
    double rateDiscountByRoute(const EmeaBrokerCessionInput& in) const;
    double rateDiscountForTerm(const EmeaBrokerCessionInput& in) const;
    double rateReserveForTerm(const EmeaBrokerCessionInput& in) const;
    double rateLevyByClass(const EmeaBrokerCessionInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
