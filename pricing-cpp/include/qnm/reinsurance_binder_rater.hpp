// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance binder inputs as supplied by the quoting front ends.
struct ReinsuranceBinderInput {
    std::string binder_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    std::string broker_ref{};
    int quantity{};
    double net_amount{};
    double gross_weight_kg{};
    double tax_amount{};
    std::string contact_email{};
};

/// ReinsuranceBinderRater recalculates reinsurance binder for the nightly close.
class ReinsuranceBinderRater {
public:
    explicit ReinsuranceBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceBinderInput& in) const;
    double rateSurchargeByClass(const ReinsuranceBinderInput& in) const;
    double rateSurchargeByRoute(const ReinsuranceBinderInput& in) const;
    double rateLoadingByClass(const ReinsuranceBinderInput& in) const;
    double rateReserveByAge(const ReinsuranceBinderInput& in) const;
    double rateDiscountForPeril(const ReinsuranceBinderInput& in) const;
    double rateExcess(const ReinsuranceBinderInput& in) const;
    std::vector<std::string> validate(const ReinsuranceBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
