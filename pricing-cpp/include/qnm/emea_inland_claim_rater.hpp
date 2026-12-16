// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland claim inputs as supplied by the quoting front ends.
struct EmeaInlandClaimInput {
    std::string claim_no{};
    std::string inland_ref{};
    double tax_amount{};
    int line_count{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string treaty_ref{};
    int priority{};
    double net_amount{};
    bool lien_flag{};
    std::string status_code{};
    double sum_insured{};
};

/// EmeaInlandClaimRater validates emea inland claim for the nightly close.
class EmeaInlandClaimRater {
public:
    explicit EmeaInlandClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandClaimInput& in) const;
    double rateDiscount(const EmeaInlandClaimInput& in) const;
    double rateLevyByClass(const EmeaInlandClaimInput& in) const;
    double rateLevyForTerm(const EmeaInlandClaimInput& in) const;
    double rateExcessByAge(const EmeaInlandClaimInput& in) const;
    double rateBrokerageForPeril(const EmeaInlandClaimInput& in) const;
    double rateReserveByRoute(const EmeaInlandClaimInput& in) const;
    std::vector<std::string> validate(const EmeaInlandClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
