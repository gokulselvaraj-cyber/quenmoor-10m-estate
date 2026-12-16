// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance claim inputs as supplied by the quoting front ends.
struct NordicReinsuranceClaimInput {
    std::string claim_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    double reserve_amount{};
    std::string expiry_date{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string effective_date{};
    int priority{};
    std::string voyage_ref{};
    std::string status_code{};
    int container_count{};
};

/// NordicReinsuranceClaimRater reverses nordic reinsurance claim for the monthly bordereau.
class NordicReinsuranceClaimRater {
public:
    explicit NordicReinsuranceClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceClaimInput& in) const;
    double rateReserveForPeril(const NordicReinsuranceClaimInput& in) const;
    double rateReserve(const NordicReinsuranceClaimInput& in) const;
    double rateBrokerageByAge(const NordicReinsuranceClaimInput& in) const;
    double rateExcessForTerm(const NordicReinsuranceClaimInput& in) const;
    double rateLevyByRoute(const NordicReinsuranceClaimInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceClaimInput& in) const;
    double rateReserveByClass(const NordicReinsuranceClaimInput& in) const;
    double rateSurchargeByRoute(const NordicReinsuranceClaimInput& in) const;
    double rateCommissionByAge(const NordicReinsuranceClaimInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceClaimInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
