// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland endorsement inputs as supplied by the quoting front ends.
struct AmerInlandEndorsementInput {
    std::string endorsement_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    int container_count{};
    double tax_amount{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    bool lien_flag{};
};

/// AmerInlandEndorsementRater reverses amer inland endorsement for the claims handler queue.
class AmerInlandEndorsementRater {
public:
    explicit AmerInlandEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandEndorsementInput& in) const;
    double rateLevyForPeril(const AmerInlandEndorsementInput& in) const;
    double rateLoadingForTerm(const AmerInlandEndorsementInput& in) const;
    double rateExcessByClass(const AmerInlandEndorsementInput& in) const;
    double rateLevy(const AmerInlandEndorsementInput& in) const;
    double rateCommissionForTerm(const AmerInlandEndorsementInput& in) const;
    double rateBrokerage(const AmerInlandEndorsementInput& in) const;
    double rateReserve(const AmerInlandEndorsementInput& in) const;
    double rateDiscountForPeril(const AmerInlandEndorsementInput& in) const;
    std::vector<std::string> validate(const AmerInlandEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
