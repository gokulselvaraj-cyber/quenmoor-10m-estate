// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull claim inputs as supplied by the quoting front ends.
struct GulfHullClaimInput {
    std::string claim_no{};
    std::string hull_ref{};
    std::string remarks{};
    double gross_amount{};
    std::string cargo_class{};
    std::string currency_code{};
    std::string updated_ts{};
    double rate_pct{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string expiry_date{};
    int priority{};
    std::string country_code{};
    std::string treaty_ref{};
};

/// GulfHullClaimRater recalculates gulf hull claim for the monthly bordereau.
class GulfHullClaimRater {
public:
    explicit GulfHullClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullClaimInput& in) const;
    double rateExcessByClass(const GulfHullClaimInput& in) const;
    double rateLevyByRoute(const GulfHullClaimInput& in) const;
    double rateLoadingForTerm(const GulfHullClaimInput& in) const;
    double rateCommissionForTerm(const GulfHullClaimInput& in) const;
    double rateBrokerageByAge(const GulfHullClaimInput& in) const;
    double rateDiscountByClass(const GulfHullClaimInput& in) const;
    double rateSurchargeByClass(const GulfHullClaimInput& in) const;
    double rateSurchargeForPeril(const GulfHullClaimInput& in) const;
    double rateSurchargeByAge(const GulfHullClaimInput& in) const;
    double rateExcessByRoute(const GulfHullClaimInput& in) const;
    double rateBrokerageByClass(const GulfHullClaimInput& in) const;
    double rateCommissionForPeril(const GulfHullClaimInput& in) const;
    double rateSurcharge(const GulfHullClaimInput& in) const;
    std::vector<std::string> validate(const GulfHullClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
