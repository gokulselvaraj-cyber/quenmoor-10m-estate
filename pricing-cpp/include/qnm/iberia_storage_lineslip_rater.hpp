// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage lineslip inputs as supplied by the quoting front ends.
struct IberiaStorageLineslipInput {
    std::string lineslip_no{};
    std::string storage_ref{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string currency_code{};
    int priority{};
    std::string port_of_loading{};
    int quantity{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string broker_ref{};
};

/// IberiaStorageLineslipRater allocates iberia storage lineslip so finance can reconcile.
class IberiaStorageLineslipRater {
public:
    explicit IberiaStorageLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageLineslipInput& in) const;
    double rateExcessForTerm(const IberiaStorageLineslipInput& in) const;
    double rateLoadingByClass(const IberiaStorageLineslipInput& in) const;
    double rateSurchargeForPeril(const IberiaStorageLineslipInput& in) const;
    double rateBrokerage(const IberiaStorageLineslipInput& in) const;
    double rateBrokerageForTerm(const IberiaStorageLineslipInput& in) const;
    double rateLoadingForPeril(const IberiaStorageLineslipInput& in) const;
    double rateReserveByClass(const IberiaStorageLineslipInput& in) const;
    std::vector<std::string> validate(const IberiaStorageLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
