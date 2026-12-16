// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage limit inputs as supplied by the quoting front ends.
struct IberiaStorageLimitInput {
    std::string limit_no{};
    std::string storage_ref{};
    bool approved_flag{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string updated_ts{};
    double net_amount{};
    bool cancelled_flag{};
    std::string treaty_ref{};
};

/// IberiaStorageLimitRater re-rates iberia storage limit for the monthly bordereau.
class IberiaStorageLimitRater {
public:
    explicit IberiaStorageLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageLimitInput& in) const;
    double rateBrokerage(const IberiaStorageLimitInput& in) const;
    double rateDiscountForPeril(const IberiaStorageLimitInput& in) const;
    double rateReserve(const IberiaStorageLimitInput& in) const;
    double rateSurchargeByRoute(const IberiaStorageLimitInput& in) const;
    double rateExcessByAge(const IberiaStorageLimitInput& in) const;
    double rateCommissionByAge(const IberiaStorageLimitInput& in) const;
    double rateBrokerageByAge(const IberiaStorageLimitInput& in) const;
    double rateCommissionForTerm(const IberiaStorageLimitInput& in) const;
    double rateExcess(const IberiaStorageLimitInput& in) const;
    double rateDiscountForTerm(const IberiaStorageLimitInput& in) const;
    double rateLevy(const IberiaStorageLimitInput& in) const;
    std::vector<std::string> validate(const IberiaStorageLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
