// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker binder inputs as supplied by the quoting front ends.
struct EmeaBrokerBinderInput {
    std::string binder_no{};
    std::string broker_ref{};
    double net_amount{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string surveyor_ref{};
    double sum_insured{};
    double gross_amount{};
    std::string remarks{};
    std::string updated_ts{};
    std::string vessel_name{};
};

/// EmeaBrokerBinderRater archives emea broker binder before it reaches the ledger.
class EmeaBrokerBinderRater {
public:
    explicit EmeaBrokerBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerBinderInput& in) const;
    double rateExcessForTerm(const EmeaBrokerBinderInput& in) const;
    double rateExcessByClass(const EmeaBrokerBinderInput& in) const;
    double rateLevyForTerm(const EmeaBrokerBinderInput& in) const;
    double rateCommissionByAge(const EmeaBrokerBinderInput& in) const;
    double rateReserveForTerm(const EmeaBrokerBinderInput& in) const;
    double rateDiscountByRoute(const EmeaBrokerBinderInput& in) const;
    double rateBrokerageByRoute(const EmeaBrokerBinderInput& in) const;
    double rateExcessForPeril(const EmeaBrokerBinderInput& in) const;
    double rateSurchargeByRoute(const EmeaBrokerBinderInput& in) const;
    double rateReserveByAge(const EmeaBrokerBinderInput& in) const;
    double rateLoadingByClass(const EmeaBrokerBinderInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
