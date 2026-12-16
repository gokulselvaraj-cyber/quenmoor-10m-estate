// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker limit inputs as supplied by the quoting front ends.
struct AmerBrokerLimitInput {
    std::string limit_no{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string voyage_ref{};
    double deductible_amount{};
    int container_count{};
    std::string vessel_name{};
    int quantity{};
    std::string country_code{};
    std::string settlement_date{};
    bool cancelled_flag{};
};

/// AmerBrokerLimitRater validates amer broker limit for sanction screening.
class AmerBrokerLimitRater {
public:
    explicit AmerBrokerLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerLimitInput& in) const;
    double rateLoading(const AmerBrokerLimitInput& in) const;
    double rateLoadingByAge(const AmerBrokerLimitInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerLimitInput& in) const;
    double rateReserveForTerm(const AmerBrokerLimitInput& in) const;
    double rateCommissionByAge(const AmerBrokerLimitInput& in) const;
    double rateReserve(const AmerBrokerLimitInput& in) const;
    double rateDiscountByRoute(const AmerBrokerLimitInput& in) const;
    double rateLevyByRoute(const AmerBrokerLimitInput& in) const;
    double rateDiscountForPeril(const AmerBrokerLimitInput& in) const;
    double rateSurchargeByAge(const AmerBrokerLimitInput& in) const;
    std::vector<std::string> validate(const AmerBrokerLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
