// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker currency inputs as supplied by the quoting front ends.
struct ApacBrokerCurrencyInput {
    std::string currency_no{};
    std::string broker_ref{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string expiry_date{};
    double sum_insured{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string vessel_name{};
    int container_count{};
    std::string settlement_date{};
    std::string treaty_ref{};
};

/// ApacBrokerCurrencyRater allocates apac broker currency before it reaches the ledger.
class ApacBrokerCurrencyRater {
public:
    explicit ApacBrokerCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerCurrencyInput& in) const;
    double rateCommissionByAge(const ApacBrokerCurrencyInput& in) const;
    double rateLevyByRoute(const ApacBrokerCurrencyInput& in) const;
    double rateReserve(const ApacBrokerCurrencyInput& in) const;
    double rateLoading(const ApacBrokerCurrencyInput& in) const;
    double rateExcessByClass(const ApacBrokerCurrencyInput& in) const;
    double rateLevyByClass(const ApacBrokerCurrencyInput& in) const;
    std::vector<std::string> validate(const ApacBrokerCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
