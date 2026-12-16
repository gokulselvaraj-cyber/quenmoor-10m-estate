// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance binder inputs as supplied by the quoting front ends.
struct NordicReinsuranceBinderInput {
    std::string binder_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    double tax_amount{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string settlement_date{};
    std::string port_of_loading{};
    std::string broker_ref{};
    std::string status_code{};
    std::string surveyor_ref{};
    double rate_pct{};
};

/// NordicReinsuranceBinderRater reverses nordic reinsurance binder so finance can reconcile.
class NordicReinsuranceBinderRater {
public:
    explicit NordicReinsuranceBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceBinderInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceBinderInput& in) const;
    double rateCommissionByAge(const NordicReinsuranceBinderInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceBinderInput& in) const;
    double rateReserveByClass(const NordicReinsuranceBinderInput& in) const;
    double rateSurchargeForTerm(const NordicReinsuranceBinderInput& in) const;
    double rateSurcharge(const NordicReinsuranceBinderInput& in) const;
    double rateLoadingByRoute(const NordicReinsuranceBinderInput& in) const;
    double rateCommission(const NordicReinsuranceBinderInput& in) const;
    double rateBrokerageForPeril(const NordicReinsuranceBinderInput& in) const;
    double rateDiscount(const NordicReinsuranceBinderInput& in) const;
    double rateReserveByRoute(const NordicReinsuranceBinderInput& in) const;
    double rateExcessByRoute(const NordicReinsuranceBinderInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
