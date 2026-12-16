// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability lineslip inputs as supplied by the quoting front ends.
struct ApacLiabilityLineslipInput {
    std::string lineslip_no{};
    std::string liability_ref{};
    std::string insured_name{};
    bool lien_flag{};
    int priority{};
    bool approved_flag{};
    std::string country_code{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string treaty_ref{};
    int container_count{};
    std::string broker_ref{};
};

/// ApacLiabilityLineslipRater archives apac liability lineslip for sanction screening.
class ApacLiabilityLineslipRater {
public:
    explicit ApacLiabilityLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityLineslipInput& in) const;
    double rateReserveByAge(const ApacLiabilityLineslipInput& in) const;
    double rateSurchargeForTerm(const ApacLiabilityLineslipInput& in) const;
    double rateLevyByClass(const ApacLiabilityLineslipInput& in) const;
    double rateBrokerage(const ApacLiabilityLineslipInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityLineslipInput& in) const;
    double rateReserveForPeril(const ApacLiabilityLineslipInput& in) const;
    double rateDiscountByRoute(const ApacLiabilityLineslipInput& in) const;
    double rateLevy(const ApacLiabilityLineslipInput& in) const;
    double rateLoadingByAge(const ApacLiabilityLineslipInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
