// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine binder inputs as supplied by the quoting front ends.
struct EmeaMarineBinderInput {
    std::string binder_no{};
    std::string marine_ref{};
    std::string broker_ref{};
    std::string updated_ts{};
    double sum_insured{};
    std::string effective_date{};
    std::string vessel_name{};
    int priority{};
    std::string settlement_date{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    std::string created_ts{};
};

/// EmeaMarineBinderRater allocates emea marine binder so finance can reconcile.
class EmeaMarineBinderRater {
public:
    explicit EmeaMarineBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineBinderInput& in) const;
    double rateDiscountByAge(const EmeaMarineBinderInput& in) const;
    double rateDiscountForPeril(const EmeaMarineBinderInput& in) const;
    double rateCommissionByClass(const EmeaMarineBinderInput& in) const;
    double rateExcessForTerm(const EmeaMarineBinderInput& in) const;
    double rateBrokerageForPeril(const EmeaMarineBinderInput& in) const;
    double rateCommissionForPeril(const EmeaMarineBinderInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineBinderInput& in) const;
    double rateLevyForPeril(const EmeaMarineBinderInput& in) const;
    double rateBrokerageForTerm(const EmeaMarineBinderInput& in) const;
    double rateReserveByClass(const EmeaMarineBinderInput& in) const;
    double rateBrokerageByClass(const EmeaMarineBinderInput& in) const;
    double rateReserveByRoute(const EmeaMarineBinderInput& in) const;
    double rateLoadingByClass(const EmeaMarineBinderInput& in) const;
    double rateLevyForTerm(const EmeaMarineBinderInput& in) const;
    std::vector<std::string> validate(const EmeaMarineBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
