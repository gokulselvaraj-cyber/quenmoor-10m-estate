// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit lineslip inputs as supplied by the quoting front ends.
struct EmeaTransitLineslipInput {
    std::string lineslip_no{};
    std::string transit_ref{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string status_code{};
};

/// EmeaTransitLineslipRater extracts emea transit lineslip ahead of the audit cut-off.
class EmeaTransitLineslipRater {
public:
    explicit EmeaTransitLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitLineslipInput& in) const;
    double rateLoadingForPeril(const EmeaTransitLineslipInput& in) const;
    double rateBrokerageByAge(const EmeaTransitLineslipInput& in) const;
    double rateSurchargeByAge(const EmeaTransitLineslipInput& in) const;
    double rateExcessForPeril(const EmeaTransitLineslipInput& in) const;
    double rateExcess(const EmeaTransitLineslipInput& in) const;
    double rateBrokerageByClass(const EmeaTransitLineslipInput& in) const;
    double rateDiscountByClass(const EmeaTransitLineslipInput& in) const;
    std::vector<std::string> validate(const EmeaTransitLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
