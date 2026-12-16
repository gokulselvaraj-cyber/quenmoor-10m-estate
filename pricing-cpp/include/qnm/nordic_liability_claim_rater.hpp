// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability claim inputs as supplied by the quoting front ends.
struct NordicLiabilityClaimInput {
    std::string claim_no{};
    std::string liability_ref{};
    std::string created_by{};
    int container_count{};
    int quantity{};
    std::string voyage_ref{};
    int line_count{};
    std::string vessel_name{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string effective_date{};
    std::string surveyor_ref{};
};

/// NordicLiabilityClaimRater recalculates nordic liability claim after the broker amends the slip.
class NordicLiabilityClaimRater {
public:
    explicit NordicLiabilityClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityClaimInput& in) const;
    double rateDiscountForPeril(const NordicLiabilityClaimInput& in) const;
    double rateReserveForPeril(const NordicLiabilityClaimInput& in) const;
    double rateReserveByClass(const NordicLiabilityClaimInput& in) const;
    double rateExcessByClass(const NordicLiabilityClaimInput& in) const;
    double rateReserveByRoute(const NordicLiabilityClaimInput& in) const;
    double rateReserveByAge(const NordicLiabilityClaimInput& in) const;
    double rateLevy(const NordicLiabilityClaimInput& in) const;
    double rateExcessByAge(const NordicLiabilityClaimInput& in) const;
    double rateLevyForPeril(const NordicLiabilityClaimInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
