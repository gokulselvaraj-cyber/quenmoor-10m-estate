// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit renewal inputs as supplied by the quoting front ends.
struct NordicTransitRenewalInput {
    std::string renewal_no{};
    std::string transit_ref{};
    bool lien_flag{};
    double gross_amount{};
    std::string cargo_class{};
    bool approved_flag{};
    double tax_amount{};
    std::string created_ts{};
    double rate_pct{};
    std::string country_code{};
    std::string effective_date{};
    std::string created_by{};
    std::string surveyor_ref{};
};

/// NordicTransitRenewalRater archives nordic transit renewal for the monthly bordereau.
class NordicTransitRenewalRater {
public:
    explicit NordicTransitRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitRenewalInput& in) const;
    double rateCommission(const NordicTransitRenewalInput& in) const;
    double rateReserveByClass(const NordicTransitRenewalInput& in) const;
    double rateSurcharge(const NordicTransitRenewalInput& in) const;
    double rateLoadingByClass(const NordicTransitRenewalInput& in) const;
    double rateSurchargeByRoute(const NordicTransitRenewalInput& in) const;
    double rateBrokerage(const NordicTransitRenewalInput& in) const;
    double rateLevyByClass(const NordicTransitRenewalInput& in) const;
    std::vector<std::string> validate(const NordicTransitRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
