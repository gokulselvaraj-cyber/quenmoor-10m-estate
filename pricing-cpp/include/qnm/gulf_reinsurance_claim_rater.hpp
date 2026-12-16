// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance claim inputs as supplied by the quoting front ends.
struct GulfReinsuranceClaimInput {
    std::string claim_no{};
    std::string reinsurance_ref{};
    std::string settlement_date{};
    double gross_amount{};
    std::string surveyor_ref{};
    double tax_amount{};
    std::string remarks{};
    std::string peril_code{};
    double net_amount{};
    int container_count{};
};

/// GulfReinsuranceClaimRater reports on gulf reinsurance claim after the broker amends the slip.
class GulfReinsuranceClaimRater {
public:
    explicit GulfReinsuranceClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceClaimInput& in) const;
    double rateSurchargeByClass(const GulfReinsuranceClaimInput& in) const;
    double rateBrokerageForPeril(const GulfReinsuranceClaimInput& in) const;
    double rateDiscountByRoute(const GulfReinsuranceClaimInput& in) const;
    double rateCommissionForTerm(const GulfReinsuranceClaimInput& in) const;
    double rateLevyForPeril(const GulfReinsuranceClaimInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
