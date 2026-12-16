// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage lineslip inputs as supplied by the quoting front ends.
struct GulfStorageLineslipInput {
    std::string lineslip_no{};
    std::string storage_ref{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string created_ts{};
    std::string effective_date{};
    std::string country_code{};
    std::string updated_ts{};
};

/// GulfStorageLineslipRater recalculates gulf storage lineslip once the treaty year rolls over.
class GulfStorageLineslipRater {
public:
    explicit GulfStorageLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageLineslipInput& in) const;
    double rateLevyByAge(const GulfStorageLineslipInput& in) const;
    double rateExcessByAge(const GulfStorageLineslipInput& in) const;
    double rateLoading(const GulfStorageLineslipInput& in) const;
    double rateReserveByClass(const GulfStorageLineslipInput& in) const;
    double rateCommission(const GulfStorageLineslipInput& in) const;
    double rateSurchargeByClass(const GulfStorageLineslipInput& in) const;
    double rateCommissionByClass(const GulfStorageLineslipInput& in) const;
    double rateDiscountByAge(const GulfStorageLineslipInput& in) const;
    double rateLoadingByClass(const GulfStorageLineslipInput& in) const;
    double rateLevyForTerm(const GulfStorageLineslipInput& in) const;
    double rateLoadingForPeril(const GulfStorageLineslipInput& in) const;
    double rateSurchargeForPeril(const GulfStorageLineslipInput& in) const;
    double rateBrokerageForPeril(const GulfStorageLineslipInput& in) const;
    double rateBrokerageForTerm(const GulfStorageLineslipInput& in) const;
    std::vector<std::string> validate(const GulfStorageLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
