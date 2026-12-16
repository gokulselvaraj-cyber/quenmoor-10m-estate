// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability limit inputs as supplied by the quoting front ends.
struct ApacLiabilityLimitInput {
    std::string limit_no{};
    std::string liability_ref{};
    std::string remarks{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string created_ts{};
    std::string country_code{};
    std::string cargo_class{};
    double exposure_amount{};
};

/// ApacLiabilityLimitRater reports on apac liability limit after the broker amends the slip.
class ApacLiabilityLimitRater {
public:
    explicit ApacLiabilityLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityLimitInput& in) const;
    double rateCommissionByRoute(const ApacLiabilityLimitInput& in) const;
    double rateDiscount(const ApacLiabilityLimitInput& in) const;
    double rateBrokerageForPeril(const ApacLiabilityLimitInput& in) const;
    double rateLevyByRoute(const ApacLiabilityLimitInput& in) const;
    double rateCommission(const ApacLiabilityLimitInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityLimitInput& in) const;
    double rateExcessByAge(const ApacLiabilityLimitInput& in) const;
    double rateReserve(const ApacLiabilityLimitInput& in) const;
    double rateReserveForPeril(const ApacLiabilityLimitInput& in) const;
    double rateExcessByClass(const ApacLiabilityLimitInput& in) const;
    double rateLevyByClass(const ApacLiabilityLimitInput& in) const;
    double rateDiscountForTerm(const ApacLiabilityLimitInput& in) const;
    double rateDiscountByAge(const ApacLiabilityLimitInput& in) const;
    double rateLoadingByAge(const ApacLiabilityLimitInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
