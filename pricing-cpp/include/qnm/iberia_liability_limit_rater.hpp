// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability limit inputs as supplied by the quoting front ends.
struct IberiaLiabilityLimitInput {
    std::string limit_no{};
    std::string liability_ref{};
    std::string vessel_name{};
    std::string remarks{};
    bool approved_flag{};
    int line_count{};
    double gross_amount{};
    std::string cargo_class{};
    std::string created_ts{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string port_of_loading{};
};

/// IberiaLiabilityLimitRater posts iberia liability limit ahead of the audit cut-off.
class IberiaLiabilityLimitRater {
public:
    explicit IberiaLiabilityLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityLimitInput& in) const;
    double rateCommission(const IberiaLiabilityLimitInput& in) const;
    double rateBrokerageByRoute(const IberiaLiabilityLimitInput& in) const;
    double rateExcessByAge(const IberiaLiabilityLimitInput& in) const;
    double rateSurchargeForPeril(const IberiaLiabilityLimitInput& in) const;
    double rateLoadingForPeril(const IberiaLiabilityLimitInput& in) const;
    double rateLevyByAge(const IberiaLiabilityLimitInput& in) const;
    double rateDiscountByAge(const IberiaLiabilityLimitInput& in) const;
    double rateReserveByRoute(const IberiaLiabilityLimitInput& in) const;
    double rateDiscountByClass(const IberiaLiabilityLimitInput& in) const;
    double rateSurchargeByClass(const IberiaLiabilityLimitInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
