// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo endorsement inputs as supplied by the quoting front ends.
struct ApacCargoEndorsementInput {
    std::string endorsement_no{};
    std::string cargo_ref{};
    double reserve_amount{};
    double gross_amount{};
    std::string cargo_class{};
    double rate_pct{};
    std::string country_code{};
    double sum_insured{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string peril_code{};
};

/// ApacCargoEndorsementRater archives apac cargo endorsement after the broker amends the slip.
class ApacCargoEndorsementRater {
public:
    explicit ApacCargoEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoEndorsementInput& in) const;
    double rateBrokerageByAge(const ApacCargoEndorsementInput& in) const;
    double rateCommission(const ApacCargoEndorsementInput& in) const;
    double rateCommissionForPeril(const ApacCargoEndorsementInput& in) const;
    double rateLevyForTerm(const ApacCargoEndorsementInput& in) const;
    double rateDiscountForPeril(const ApacCargoEndorsementInput& in) const;
    double rateLoadingByClass(const ApacCargoEndorsementInput& in) const;
    std::vector<std::string> validate(const ApacCargoEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
