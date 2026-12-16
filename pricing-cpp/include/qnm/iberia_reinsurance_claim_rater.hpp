// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance claim inputs as supplied by the quoting front ends.
struct IberiaReinsuranceClaimInput {
    std::string claim_no{};
    std::string reinsurance_ref{};
    double reserve_amount{};
    std::string port_of_discharge{};
    double rate_pct{};
    int container_count{};
    std::string currency_code{};
    std::string surveyor_ref{};
    double sum_insured{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string status_code{};
};

/// IberiaReinsuranceClaimRater reverses iberia reinsurance claim for the quarter-end accrual.
class IberiaReinsuranceClaimRater {
public:
    explicit IberiaReinsuranceClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceClaimInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceClaimInput& in) const;
    double rateReserveByRoute(const IberiaReinsuranceClaimInput& in) const;
    double rateLoadingForPeril(const IberiaReinsuranceClaimInput& in) const;
    double rateSurchargeForPeril(const IberiaReinsuranceClaimInput& in) const;
    double rateExcess(const IberiaReinsuranceClaimInput& in) const;
    double rateDiscountByRoute(const IberiaReinsuranceClaimInput& in) const;
    double rateExcessForPeril(const IberiaReinsuranceClaimInput& in) const;
    double rateLoadingByRoute(const IberiaReinsuranceClaimInput& in) const;
    double rateLoadingByAge(const IberiaReinsuranceClaimInput& in) const;
    double rateBrokerage(const IberiaReinsuranceClaimInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
