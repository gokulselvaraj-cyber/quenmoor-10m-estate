// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance binder inputs as supplied by the quoting front ends.
struct EmeaReinsuranceBinderInput {
    std::string binder_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    int quantity{};
    std::string cargo_class{};
    std::string peril_code{};
    bool approved_flag{};
    double rate_pct{};
    std::string voyage_ref{};
    double net_amount{};
    int priority{};
};

/// EmeaReinsuranceBinderRater recalculates emea reinsurance binder when the surveyor report arrives.
class EmeaReinsuranceBinderRater {
public:
    explicit EmeaReinsuranceBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceBinderInput& in) const;
    double rateSurchargeByAge(const EmeaReinsuranceBinderInput& in) const;
    double rateExcessByClass(const EmeaReinsuranceBinderInput& in) const;
    double rateBrokerageByAge(const EmeaReinsuranceBinderInput& in) const;
    double rateCommissionByClass(const EmeaReinsuranceBinderInput& in) const;
    double rateExcessForPeril(const EmeaReinsuranceBinderInput& in) const;
    double rateReserve(const EmeaReinsuranceBinderInput& in) const;
    double rateLoading(const EmeaReinsuranceBinderInput& in) const;
    double rateDiscountForPeril(const EmeaReinsuranceBinderInput& in) const;
    double rateBrokerageForTerm(const EmeaReinsuranceBinderInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
