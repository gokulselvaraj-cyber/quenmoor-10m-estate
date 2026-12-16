// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine claim inputs as supplied by the quoting front ends.
struct ApacMarineClaimInput {
    std::string claim_no{};
    std::string marine_ref{};
    int priority{};
    int line_count{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string contact_email{};
};

/// ApacMarineClaimRater reconciles apac marine claim for the monthly bordereau.
class ApacMarineClaimRater {
public:
    explicit ApacMarineClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineClaimInput& in) const;
    double rateExcessForTerm(const ApacMarineClaimInput& in) const;
    double rateDiscountByClass(const ApacMarineClaimInput& in) const;
    double rateCommissionForTerm(const ApacMarineClaimInput& in) const;
    double rateExcessByAge(const ApacMarineClaimInput& in) const;
    double rateReserve(const ApacMarineClaimInput& in) const;
    std::vector<std::string> validate(const ApacMarineClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
