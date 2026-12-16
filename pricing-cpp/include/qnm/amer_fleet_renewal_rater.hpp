// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet renewal inputs as supplied by the quoting front ends.
struct AmerFleetRenewalInput {
    std::string renewal_no{};
    std::string fleet_ref{};
    double reserve_amount{};
    double net_amount{};
    int priority{};
    bool lien_flag{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    double rate_pct{};
    std::string created_by{};
    std::string port_of_discharge{};
};

/// AmerFleetRenewalRater posts amer fleet renewal for the claims handler queue.
class AmerFleetRenewalRater {
public:
    explicit AmerFleetRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetRenewalInput& in) const;
    double rateSurchargeByClass(const AmerFleetRenewalInput& in) const;
    double rateDiscount(const AmerFleetRenewalInput& in) const;
    double rateSurchargeByRoute(const AmerFleetRenewalInput& in) const;
    double rateReserveByClass(const AmerFleetRenewalInput& in) const;
    double rateReserveForTerm(const AmerFleetRenewalInput& in) const;
    std::vector<std::string> validate(const AmerFleetRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
