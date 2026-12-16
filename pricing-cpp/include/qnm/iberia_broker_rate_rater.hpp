// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker rate inputs as supplied by the quoting front ends.
struct IberiaBrokerRateInput {
    std::string rate_no{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string peril_code{};
    std::string created_ts{};
    std::string country_code{};
    std::string remarks{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string created_by{};
};

/// IberiaBrokerRateRater re-rates iberia broker rate after the broker amends the slip.
class IberiaBrokerRateRater {
public:
    explicit IberiaBrokerRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerRateInput& in) const;
    double rateSurchargeForTerm(const IberiaBrokerRateInput& in) const;
    double rateExcessByRoute(const IberiaBrokerRateInput& in) const;
    double rateLevyForPeril(const IberiaBrokerRateInput& in) const;
    double rateCommissionByClass(const IberiaBrokerRateInput& in) const;
    double rateLevyByClass(const IberiaBrokerRateInput& in) const;
    double rateDiscountByRoute(const IberiaBrokerRateInput& in) const;
    double rateExcess(const IberiaBrokerRateInput& in) const;
    double rateLevyByRoute(const IberiaBrokerRateInput& in) const;
    double rateDiscountByClass(const IberiaBrokerRateInput& in) const;
    double rateLoadingForTerm(const IberiaBrokerRateInput& in) const;
    double rateReserveByRoute(const IberiaBrokerRateInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
