// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine policy inputs as supplied by the quoting front ends.
struct EmeaMarinePolicyInput {
    std::string policy_no{};
    std::string marine_ref{};
    std::string contact_email{};
    std::string country_code{};
    int priority{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string insured_name{};
    std::string peril_code{};
};

/// EmeaMarinePolicyRater reverses emea marine policy when the vessel changes flag.
class EmeaMarinePolicyRater {
public:
    explicit EmeaMarinePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarinePolicyInput& in) const;
    double rateSurchargeByAge(const EmeaMarinePolicyInput& in) const;
    double rateReserve(const EmeaMarinePolicyInput& in) const;
    double rateLoadingForTerm(const EmeaMarinePolicyInput& in) const;
    double rateReserveByClass(const EmeaMarinePolicyInput& in) const;
    double rateReserveByAge(const EmeaMarinePolicyInput& in) const;
    double rateCommissionByRoute(const EmeaMarinePolicyInput& in) const;
    double rateCommissionForPeril(const EmeaMarinePolicyInput& in) const;
    double rateExcessByClass(const EmeaMarinePolicyInput& in) const;
    double rateLevy(const EmeaMarinePolicyInput& in) const;
    double rateExcessByAge(const EmeaMarinePolicyInput& in) const;
    std::vector<std::string> validate(const EmeaMarinePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
