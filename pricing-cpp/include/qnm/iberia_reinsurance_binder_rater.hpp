// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance binder inputs as supplied by the quoting front ends.
struct IberiaReinsuranceBinderInput {
    std::string binder_no{};
    std::string reinsurance_ref{};
    std::string currency_code{};
    bool approved_flag{};
    std::string broker_ref{};
    int priority{};
    std::string port_of_loading{};
    double net_amount{};
    double gross_weight_kg{};
    std::string peril_code{};
};

/// IberiaReinsuranceBinderRater screens iberia reinsurance binder so finance can reconcile.
class IberiaReinsuranceBinderRater {
public:
    explicit IberiaReinsuranceBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceBinderInput& in) const;
    double rateLoadingForTerm(const IberiaReinsuranceBinderInput& in) const;
    double rateReserveByClass(const IberiaReinsuranceBinderInput& in) const;
    double rateSurchargeByAge(const IberiaReinsuranceBinderInput& in) const;
    double rateCommissionForPeril(const IberiaReinsuranceBinderInput& in) const;
    double rateBrokerageByClass(const IberiaReinsuranceBinderInput& in) const;
    double rateBrokerageByRoute(const IberiaReinsuranceBinderInput& in) const;
    double rateExcessForPeril(const IberiaReinsuranceBinderInput& in) const;
    double rateLoadingByAge(const IberiaReinsuranceBinderInput& in) const;
    double rateBrokerageForPeril(const IberiaReinsuranceBinderInput& in) const;
    double rateExcessForTerm(const IberiaReinsuranceBinderInput& in) const;
    double rateDiscountByRoute(const IberiaReinsuranceBinderInput& in) const;
    double rateLoadingByRoute(const IberiaReinsuranceBinderInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceBinderInput& in) const;
    double rateSurchargeForPeril(const IberiaReinsuranceBinderInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
