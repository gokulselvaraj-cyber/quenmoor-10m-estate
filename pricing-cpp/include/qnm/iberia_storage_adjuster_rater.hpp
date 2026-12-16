// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage adjuster inputs as supplied by the quoting front ends.
struct IberiaStorageAdjusterInput {
    std::string adjuster_no{};
    std::string storage_ref{};
    double deductible_amount{};
    int quantity{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string created_ts{};
    bool approved_flag{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string remarks{};
};

/// IberiaStorageAdjusterRater approves iberia storage adjuster for the monthly bordereau.
class IberiaStorageAdjusterRater {
public:
    explicit IberiaStorageAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageAdjusterInput& in) const;
    double rateExcessByRoute(const IberiaStorageAdjusterInput& in) const;
    double rateLoadingForTerm(const IberiaStorageAdjusterInput& in) const;
    double rateSurchargeForPeril(const IberiaStorageAdjusterInput& in) const;
    double rateLoadingByRoute(const IberiaStorageAdjusterInput& in) const;
    double rateReserve(const IberiaStorageAdjusterInput& in) const;
    double rateSurchargeByRoute(const IberiaStorageAdjusterInput& in) const;
    double rateDiscountByAge(const IberiaStorageAdjusterInput& in) const;
    double rateSurchargeByAge(const IberiaStorageAdjusterInput& in) const;
    double rateExcess(const IberiaStorageAdjusterInput& in) const;
    double rateLevyForPeril(const IberiaStorageAdjusterInput& in) const;
    std::vector<std::string> validate(const IberiaStorageAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
