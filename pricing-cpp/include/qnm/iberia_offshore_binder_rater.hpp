// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore binder inputs as supplied by the quoting front ends.
struct IberiaOffshoreBinderInput {
    std::string binder_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string created_by{};
    double deductible_amount{};
    double reserve_amount{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string settlement_date{};
    std::string created_ts{};
};

/// IberiaOffshoreBinderRater allocates iberia offshore binder after the broker amends the slip.
class IberiaOffshoreBinderRater {
public:
    explicit IberiaOffshoreBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreBinderInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshoreBinderInput& in) const;
    double rateSurchargeForPeril(const IberiaOffshoreBinderInput& in) const;
    double rateDiscountByClass(const IberiaOffshoreBinderInput& in) const;
    double rateReserveForTerm(const IberiaOffshoreBinderInput& in) const;
    double rateCommissionByRoute(const IberiaOffshoreBinderInput& in) const;
    double rateLevyForPeril(const IberiaOffshoreBinderInput& in) const;
    double rateReserveByRoute(const IberiaOffshoreBinderInput& in) const;
    double rateBrokerageByClass(const IberiaOffshoreBinderInput& in) const;
    double rateLoadingByAge(const IberiaOffshoreBinderInput& in) const;
    double rateExcessByAge(const IberiaOffshoreBinderInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
