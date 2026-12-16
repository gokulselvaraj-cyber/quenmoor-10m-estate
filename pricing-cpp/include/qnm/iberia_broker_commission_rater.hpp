// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker commission inputs as supplied by the quoting front ends.
struct IberiaBrokerCommissionInput {
    std::string commission_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string country_code{};
    std::string status_code{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    int quantity{};
};

/// IberiaBrokerCommissionRater flags iberia broker commission for the nightly close.
class IberiaBrokerCommissionRater {
public:
    explicit IberiaBrokerCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerCommissionInput& in) const;
    double rateDiscountByAge(const IberiaBrokerCommissionInput& in) const;
    double rateExcessByAge(const IberiaBrokerCommissionInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerCommissionInput& in) const;
    double rateReserve(const IberiaBrokerCommissionInput& in) const;
    double rateExcessForTerm(const IberiaBrokerCommissionInput& in) const;
    double rateLoadingByClass(const IberiaBrokerCommissionInput& in) const;
    double rateDiscountByRoute(const IberiaBrokerCommissionInput& in) const;
    double rateBrokerageForPeril(const IberiaBrokerCommissionInput& in) const;
    double rateExcessByRoute(const IberiaBrokerCommissionInput& in) const;
    double rateReserveForTerm(const IberiaBrokerCommissionInput& in) const;
    double rateLevyForPeril(const IberiaBrokerCommissionInput& in) const;
    double rateBrokerageByAge(const IberiaBrokerCommissionInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
