// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland instalment inputs as supplied by the quoting front ends.
struct AmerInlandInstalmentInput {
    std::string instalment_no{};
    std::string inland_ref{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string contact_email{};
    bool cancelled_flag{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string cargo_class{};
};

/// AmerInlandInstalmentRater allocates amer inland instalment for the quarter-end accrual.
class AmerInlandInstalmentRater {
public:
    explicit AmerInlandInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandInstalmentInput& in) const;
    double rateLevyForTerm(const AmerInlandInstalmentInput& in) const;
    double rateReserveForTerm(const AmerInlandInstalmentInput& in) const;
    double rateLoadingForPeril(const AmerInlandInstalmentInput& in) const;
    double rateExcessByAge(const AmerInlandInstalmentInput& in) const;
    std::vector<std::string> validate(const AmerInlandInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
