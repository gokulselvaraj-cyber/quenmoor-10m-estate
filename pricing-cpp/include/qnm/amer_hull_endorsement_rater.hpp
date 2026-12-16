// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull endorsement inputs as supplied by the quoting front ends.
struct AmerHullEndorsementInput {
    std::string endorsement_no{};
    std::string hull_ref{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string expiry_date{};
    double gross_amount{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    double rate_pct{};
    int quantity{};
    double sum_insured{};
    int priority{};
};

/// AmerHullEndorsementRater screens amer hull endorsement so finance can reconcile.
class AmerHullEndorsementRater {
public:
    explicit AmerHullEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullEndorsementInput& in) const;
    double rateLoadingByRoute(const AmerHullEndorsementInput& in) const;
    double rateSurchargeByAge(const AmerHullEndorsementInput& in) const;
    double rateBrokerageForTerm(const AmerHullEndorsementInput& in) const;
    double rateBrokerageForPeril(const AmerHullEndorsementInput& in) const;
    double rateSurchargeForTerm(const AmerHullEndorsementInput& in) const;
    double rateLoadingForPeril(const AmerHullEndorsementInput& in) const;
    std::vector<std::string> validate(const AmerHullEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
