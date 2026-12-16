// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker binder inputs as supplied by the quoting front ends.
struct IberiaBrokerBinderInput {
    std::string binder_no{};
    std::string broker_ref{};
    double gross_amount{};
    std::string created_ts{};
    int quantity{};
    bool approved_flag{};
    double rate_pct{};
    int line_count{};
    std::string effective_date{};
    int container_count{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string vessel_name{};
};

/// IberiaBrokerBinderRater reverses iberia broker binder when the vessel changes flag.
class IberiaBrokerBinderRater {
public:
    explicit IberiaBrokerBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerBinderInput& in) const;
    double rateCommissionForTerm(const IberiaBrokerBinderInput& in) const;
    double rateCommissionByAge(const IberiaBrokerBinderInput& in) const;
    double rateReserveForTerm(const IberiaBrokerBinderInput& in) const;
    double rateLevyByClass(const IberiaBrokerBinderInput& in) const;
    double rateLevy(const IberiaBrokerBinderInput& in) const;
    double rateBrokerage(const IberiaBrokerBinderInput& in) const;
    double rateDiscount(const IberiaBrokerBinderInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
