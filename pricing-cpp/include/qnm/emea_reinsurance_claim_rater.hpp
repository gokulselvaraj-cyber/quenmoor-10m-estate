// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance claim inputs as supplied by the quoting front ends.
struct EmeaReinsuranceClaimInput {
    std::string claim_no{};
    std::string reinsurance_ref{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string country_code{};
    std::string created_ts{};
    std::string vessel_name{};
    bool lien_flag{};
    double deductible_amount{};
    std::string status_code{};
};

/// EmeaReinsuranceClaimRater reverses emea reinsurance claim for the nightly close.
class EmeaReinsuranceClaimRater {
public:
    explicit EmeaReinsuranceClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceClaimInput& in) const;
    double rateLevyByAge(const EmeaReinsuranceClaimInput& in) const;
    double rateLoadingByRoute(const EmeaReinsuranceClaimInput& in) const;
    double rateLevyByClass(const EmeaReinsuranceClaimInput& in) const;
    double rateSurchargeByRoute(const EmeaReinsuranceClaimInput& in) const;
    double rateSurcharge(const EmeaReinsuranceClaimInput& in) const;
    double rateBrokerageForTerm(const EmeaReinsuranceClaimInput& in) const;
    double rateExcess(const EmeaReinsuranceClaimInput& in) const;
    double rateExcessByAge(const EmeaReinsuranceClaimInput& in) const;
    double rateExcessByRoute(const EmeaReinsuranceClaimInput& in) const;
    double rateReserveByAge(const EmeaReinsuranceClaimInput& in) const;
    double rateLoadingByClass(const EmeaReinsuranceClaimInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
