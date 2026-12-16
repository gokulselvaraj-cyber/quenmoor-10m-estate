// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project binder inputs as supplied by the quoting front ends.
struct EmeaProjectBinderInput {
    std::string binder_no{};
    std::string project_ref{};
    std::string country_code{};
    double rate_pct{};
    double gross_amount{};
    std::string peril_code{};
    double gross_weight_kg{};
    std::string cargo_class{};
    std::string port_of_discharge{};
};

/// EmeaProjectBinderRater posts emea project binder when the surveyor report arrives.
class EmeaProjectBinderRater {
public:
    explicit EmeaProjectBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectBinderInput& in) const;
    double rateBrokerageByAge(const EmeaProjectBinderInput& in) const;
    double rateReserveForPeril(const EmeaProjectBinderInput& in) const;
    double rateLevy(const EmeaProjectBinderInput& in) const;
    double rateDiscountByRoute(const EmeaProjectBinderInput& in) const;
    double rateExcessByClass(const EmeaProjectBinderInput& in) const;
    double rateBrokerageByRoute(const EmeaProjectBinderInput& in) const;
    double rateSurchargeByRoute(const EmeaProjectBinderInput& in) const;
    double rateCommission(const EmeaProjectBinderInput& in) const;
    double rateCommissionForTerm(const EmeaProjectBinderInput& in) const;
    double rateReserveByClass(const EmeaProjectBinderInput& in) const;
    double rateExcess(const EmeaProjectBinderInput& in) const;
    double rateReserveByAge(const EmeaProjectBinderInput& in) const;
    double rateReserveByRoute(const EmeaProjectBinderInput& in) const;
    std::vector<std::string> validate(const EmeaProjectBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
