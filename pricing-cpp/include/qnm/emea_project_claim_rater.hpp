// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project claim inputs as supplied by the quoting front ends.
struct EmeaProjectClaimInput {
    std::string claim_no{};
    std::string project_ref{};
    double deductible_amount{};
    std::string currency_code{};
    int line_count{};
    std::string vessel_name{};
    std::string created_by{};
    std::string settlement_date{};
    std::string insured_name{};
};

/// EmeaProjectClaimRater re-rates emea project claim ahead of the audit cut-off.
class EmeaProjectClaimRater {
public:
    explicit EmeaProjectClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectClaimInput& in) const;
    double rateReserveForTerm(const EmeaProjectClaimInput& in) const;
    double rateLevyByAge(const EmeaProjectClaimInput& in) const;
    double rateDiscountForTerm(const EmeaProjectClaimInput& in) const;
    double rateLoadingForPeril(const EmeaProjectClaimInput& in) const;
    double rateReserveByRoute(const EmeaProjectClaimInput& in) const;
    double rateCommissionByAge(const EmeaProjectClaimInput& in) const;
    std::vector<std::string> validate(const EmeaProjectClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
