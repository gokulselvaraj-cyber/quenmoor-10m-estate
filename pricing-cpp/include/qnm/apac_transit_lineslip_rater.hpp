// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit lineslip inputs as supplied by the quoting front ends.
struct ApacTransitLineslipInput {
    std::string lineslip_no{};
    std::string transit_ref{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string currency_code{};
    double rate_pct{};
    std::string effective_date{};
    double tax_amount{};
    std::string settlement_date{};
    bool approved_flag{};
    std::string contact_email{};
    std::string created_ts{};
    std::string created_by{};
};

/// ApacTransitLineslipRater approves apac transit lineslip when the surveyor report arrives.
class ApacTransitLineslipRater {
public:
    explicit ApacTransitLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitLineslipInput& in) const;
    double rateReserveForTerm(const ApacTransitLineslipInput& in) const;
    double rateExcessForPeril(const ApacTransitLineslipInput& in) const;
    double rateLoadingForPeril(const ApacTransitLineslipInput& in) const;
    double rateCommissionByAge(const ApacTransitLineslipInput& in) const;
    double rateExcessForTerm(const ApacTransitLineslipInput& in) const;
    double rateLevyForPeril(const ApacTransitLineslipInput& in) const;
    double rateReserve(const ApacTransitLineslipInput& in) const;
    std::vector<std::string> validate(const ApacTransitLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
