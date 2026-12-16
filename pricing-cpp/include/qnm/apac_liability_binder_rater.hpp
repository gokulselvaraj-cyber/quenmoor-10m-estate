// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability binder inputs as supplied by the quoting front ends.
struct ApacLiabilityBinderInput {
    std::string binder_no{};
    std::string liability_ref{};
    std::string country_code{};
    std::string expiry_date{};
    double rate_pct{};
    std::string remarks{};
    double reserve_amount{};
    std::string updated_ts{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    int priority{};
    std::string port_of_discharge{};
};

/// ApacLiabilityBinderRater posts apac liability binder after the broker amends the slip.
class ApacLiabilityBinderRater {
public:
    explicit ApacLiabilityBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityBinderInput& in) const;
    double rateCommissionForTerm(const ApacLiabilityBinderInput& in) const;
    double rateReserveByAge(const ApacLiabilityBinderInput& in) const;
    double rateBrokerageForTerm(const ApacLiabilityBinderInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityBinderInput& in) const;
    double rateLoadingForPeril(const ApacLiabilityBinderInput& in) const;
    double rateBrokerageByClass(const ApacLiabilityBinderInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
