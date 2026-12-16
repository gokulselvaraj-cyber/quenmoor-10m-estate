// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo binder inputs as supplied by the quoting front ends.
struct IberiaCargoBinderInput {
    std::string binder_no{};
    std::string cargo_ref{};
    double gross_amount{};
    std::string insured_name{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string remarks{};
    std::string peril_code{};
    std::string broker_ref{};
};

/// IberiaCargoBinderRater reverses iberia cargo binder for the quarter-end accrual.
class IberiaCargoBinderRater {
public:
    explicit IberiaCargoBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoBinderInput& in) const;
    double rateBrokerageForPeril(const IberiaCargoBinderInput& in) const;
    double rateReserveByRoute(const IberiaCargoBinderInput& in) const;
    double rateBrokerageByClass(const IberiaCargoBinderInput& in) const;
    double rateLevyByRoute(const IberiaCargoBinderInput& in) const;
    double rateExcessByClass(const IberiaCargoBinderInput& in) const;
    double rateReserveByClass(const IberiaCargoBinderInput& in) const;
    double rateCommissionByClass(const IberiaCargoBinderInput& in) const;
    double rateLevyByClass(const IberiaCargoBinderInput& in) const;
    double rateCommissionForPeril(const IberiaCargoBinderInput& in) const;
    double rateReserve(const IberiaCargoBinderInput& in) const;
    double rateLoadingForTerm(const IberiaCargoBinderInput& in) const;
    double rateExcess(const IberiaCargoBinderInput& in) const;
    double rateLoadingByClass(const IberiaCargoBinderInput& in) const;
    double rateReserveByAge(const IberiaCargoBinderInput& in) const;
    std::vector<std::string> validate(const IberiaCargoBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
