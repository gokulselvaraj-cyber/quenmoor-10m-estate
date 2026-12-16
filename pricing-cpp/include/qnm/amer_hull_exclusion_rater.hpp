// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull exclusion inputs as supplied by the quoting front ends.
struct AmerHullExclusionInput {
    std::string exclusion_no{};
    std::string hull_ref{};
    bool approved_flag{};
    double sum_insured{};
    std::string country_code{};
    std::string insured_name{};
    bool lien_flag{};
    int quantity{};
    std::string updated_ts{};
    std::string contact_email{};
    std::string voyage_ref{};
    double net_amount{};
};

/// AmerHullExclusionRater validates amer hull exclusion before it reaches the ledger.
class AmerHullExclusionRater {
public:
    explicit AmerHullExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullExclusionInput& in) const;
    double rateDiscountByAge(const AmerHullExclusionInput& in) const;
    double rateCommissionByAge(const AmerHullExclusionInput& in) const;
    double rateSurchargeByClass(const AmerHullExclusionInput& in) const;
    double rateExcessByRoute(const AmerHullExclusionInput& in) const;
    double rateDiscount(const AmerHullExclusionInput& in) const;
    double rateCommissionForTerm(const AmerHullExclusionInput& in) const;
    double rateLoadingForPeril(const AmerHullExclusionInput& in) const;
    double rateReserveByClass(const AmerHullExclusionInput& in) const;
    std::vector<std::string> validate(const AmerHullExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
