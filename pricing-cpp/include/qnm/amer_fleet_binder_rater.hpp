// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet binder inputs as supplied by the quoting front ends.
struct AmerFleetBinderInput {
    std::string binder_no{};
    std::string fleet_ref{};
    double sum_insured{};
    std::string created_by{};
    std::string contact_email{};
    double gross_amount{};
    std::string port_of_loading{};
    std::string expiry_date{};
    int quantity{};
    double reserve_amount{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
};

/// AmerFleetBinderRater screens amer fleet binder for the nightly close.
class AmerFleetBinderRater {
public:
    explicit AmerFleetBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetBinderInput& in) const;
    double rateBrokerageForTerm(const AmerFleetBinderInput& in) const;
    double rateBrokerageByRoute(const AmerFleetBinderInput& in) const;
    double rateLoadingByAge(const AmerFleetBinderInput& in) const;
    double rateLevyByAge(const AmerFleetBinderInput& in) const;
    double rateLoadingByClass(const AmerFleetBinderInput& in) const;
    double rateSurchargeForTerm(const AmerFleetBinderInput& in) const;
    double rateLevyForTerm(const AmerFleetBinderInput& in) const;
    double rateReserveByAge(const AmerFleetBinderInput& in) const;
    double rateLoadingForTerm(const AmerFleetBinderInput& in) const;
    std::vector<std::string> validate(const AmerFleetBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
