// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project lineslip inputs as supplied by the quoting front ends.
struct EmeaProjectLineslipInput {
    std::string lineslip_no{};
    std::string project_ref{};
    std::string broker_ref{};
    int container_count{};
    std::string updated_ts{};
    double reserve_amount{};
    bool approved_flag{};
    std::string created_by{};
    std::string country_code{};
    std::string currency_code{};
};

/// EmeaProjectLineslipRater re-rates emea project lineslip when the vessel changes flag.
class EmeaProjectLineslipRater {
public:
    explicit EmeaProjectLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectLineslipInput& in) const;
    double rateLoadingByClass(const EmeaProjectLineslipInput& in) const;
    double rateLoadingForPeril(const EmeaProjectLineslipInput& in) const;
    double rateDiscountByAge(const EmeaProjectLineslipInput& in) const;
    double rateReserveByRoute(const EmeaProjectLineslipInput& in) const;
    double rateDiscountByClass(const EmeaProjectLineslipInput& in) const;
    double rateLevyForTerm(const EmeaProjectLineslipInput& in) const;
    double rateExcessByRoute(const EmeaProjectLineslipInput& in) const;
    double rateSurcharge(const EmeaProjectLineslipInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectLineslipInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectLineslipInput& in) const;
    double rateCommissionByClass(const EmeaProjectLineslipInput& in) const;
    std::vector<std::string> validate(const EmeaProjectLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
