// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker clause inputs as supplied by the quoting front ends.
struct IberiaBrokerClauseInput {
    std::string clause_no{};
    std::string broker_ref{};
    std::string status_code{};
    double gross_amount{};
    double net_amount{};
    double rate_pct{};
    std::string country_code{};
    int quantity{};
    std::string expiry_date{};
    double sum_insured{};
    std::string contact_email{};
};

/// IberiaBrokerClauseRater validates iberia broker clause for sanction screening.
class IberiaBrokerClauseRater {
public:
    explicit IberiaBrokerClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerClauseInput& in) const;
    double rateDiscountByRoute(const IberiaBrokerClauseInput& in) const;
    double rateLoadingForPeril(const IberiaBrokerClauseInput& in) const;
    double rateReserveForPeril(const IberiaBrokerClauseInput& in) const;
    double rateBrokerage(const IberiaBrokerClauseInput& in) const;
    double rateLevyByRoute(const IberiaBrokerClauseInput& in) const;
    double rateLevy(const IberiaBrokerClauseInput& in) const;
    double rateReserveByAge(const IberiaBrokerClauseInput& in) const;
    double rateSurcharge(const IberiaBrokerClauseInput& in) const;
    double rateLevyForTerm(const IberiaBrokerClauseInput& in) const;
    double rateCommission(const IberiaBrokerClauseInput& in) const;
    double rateReserveByRoute(const IberiaBrokerClauseInput& in) const;
    double rateReserve(const IberiaBrokerClauseInput& in) const;
    double rateLoadingByRoute(const IberiaBrokerClauseInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
