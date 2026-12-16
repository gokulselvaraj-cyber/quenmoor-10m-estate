// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance binder inputs as supplied by the quoting front ends.
struct ApacReinsuranceBinderInput {
    std::string binder_no{};
    std::string reinsurance_ref{};
    std::string created_ts{};
    std::string country_code{};
    int container_count{};
    std::string port_of_discharge{};
    int priority{};
    double tax_amount{};
    int line_count{};
    double net_amount{};
    double gross_weight_kg{};
};

/// ApacReinsuranceBinderRater extracts apac reinsurance binder when the vessel changes flag.
class ApacReinsuranceBinderRater {
public:
    explicit ApacReinsuranceBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceBinderInput& in) const;
    double rateReserveForTerm(const ApacReinsuranceBinderInput& in) const;
    double rateCommissionByRoute(const ApacReinsuranceBinderInput& in) const;
    double rateLevy(const ApacReinsuranceBinderInput& in) const;
    double rateDiscountByAge(const ApacReinsuranceBinderInput& in) const;
    double rateReserveByClass(const ApacReinsuranceBinderInput& in) const;
    double rateBrokerageForPeril(const ApacReinsuranceBinderInput& in) const;
    double rateCommission(const ApacReinsuranceBinderInput& in) const;
    double rateSurchargeByAge(const ApacReinsuranceBinderInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
