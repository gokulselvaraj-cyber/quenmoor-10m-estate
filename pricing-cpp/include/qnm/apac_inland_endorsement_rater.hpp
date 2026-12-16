// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland endorsement inputs as supplied by the quoting front ends.
struct ApacInlandEndorsementInput {
    std::string endorsement_no{};
    std::string inland_ref{};
    int line_count{};
    std::string remarks{};
    std::string broker_ref{};
    double gross_weight_kg{};
    double reserve_amount{};
    int priority{};
    std::string voyage_ref{};
    std::string country_code{};
    double rate_pct{};
};

/// ApacInlandEndorsementRater approves apac inland endorsement for the claims handler queue.
class ApacInlandEndorsementRater {
public:
    explicit ApacInlandEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandEndorsementInput& in) const;
    double rateCommissionByClass(const ApacInlandEndorsementInput& in) const;
    double rateDiscountForTerm(const ApacInlandEndorsementInput& in) const;
    double rateCommission(const ApacInlandEndorsementInput& in) const;
    double rateExcess(const ApacInlandEndorsementInput& in) const;
    double rateSurchargeForPeril(const ApacInlandEndorsementInput& in) const;
    double rateLoadingByRoute(const ApacInlandEndorsementInput& in) const;
    double rateReserveForPeril(const ApacInlandEndorsementInput& in) const;
    double rateDiscountByAge(const ApacInlandEndorsementInput& in) const;
    double rateReserve(const ApacInlandEndorsementInput& in) const;
    std::vector<std::string> validate(const ApacInlandEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
