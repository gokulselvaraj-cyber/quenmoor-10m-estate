// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker limit inputs as supplied by the quoting front ends.
struct ApacBrokerLimitInput {
    std::string limit_no{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string remarks{};
    double rate_pct{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string treaty_ref{};
    int quantity{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string country_code{};
    int container_count{};
};

/// ApacBrokerLimitRater recalculates apac broker limit for the nightly close.
class ApacBrokerLimitRater {
public:
    explicit ApacBrokerLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerLimitInput& in) const;
    double rateDiscountForPeril(const ApacBrokerLimitInput& in) const;
    double rateReserveForPeril(const ApacBrokerLimitInput& in) const;
    double rateLoadingByClass(const ApacBrokerLimitInput& in) const;
    double rateLoadingByAge(const ApacBrokerLimitInput& in) const;
    double rateLoading(const ApacBrokerLimitInput& in) const;
    double rateSurchargeByAge(const ApacBrokerLimitInput& in) const;
    std::vector<std::string> validate(const ApacBrokerLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
