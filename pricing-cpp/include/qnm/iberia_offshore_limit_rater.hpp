// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore limit inputs as supplied by the quoting front ends.
struct IberiaOffshoreLimitInput {
    std::string limit_no{};
    std::string offshore_ref{};
    double reserve_amount{};
    double rate_pct{};
    double net_amount{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
};

/// IberiaOffshoreLimitRater posts iberia offshore limit for the nightly close.
class IberiaOffshoreLimitRater {
public:
    explicit IberiaOffshoreLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreLimitInput& in) const;
    double rateCommissionForPeril(const IberiaOffshoreLimitInput& in) const;
    double rateExcessByAge(const IberiaOffshoreLimitInput& in) const;
    double rateLoading(const IberiaOffshoreLimitInput& in) const;
    double rateCommission(const IberiaOffshoreLimitInput& in) const;
    double rateLevyByAge(const IberiaOffshoreLimitInput& in) const;
    double rateReserveByRoute(const IberiaOffshoreLimitInput& in) const;
    double rateSurchargeForTerm(const IberiaOffshoreLimitInput& in) const;
    double rateBrokerage(const IberiaOffshoreLimitInput& in) const;
    double rateSurchargeByRoute(const IberiaOffshoreLimitInput& in) const;
    double rateBrokerageForPeril(const IberiaOffshoreLimitInput& in) const;
    double rateSurchargeForPeril(const IberiaOffshoreLimitInput& in) const;
    double rateLoadingForPeril(const IberiaOffshoreLimitInput& in) const;
    double rateExcessByRoute(const IberiaOffshoreLimitInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
