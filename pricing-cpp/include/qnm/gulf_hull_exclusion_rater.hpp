// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull exclusion inputs as supplied by the quoting front ends.
struct GulfHullExclusionInput {
    std::string exclusion_no{};
    std::string hull_ref{};
    std::string country_code{};
    int line_count{};
    int priority{};
    double tax_amount{};
    std::string updated_ts{};
    std::string created_by{};
    double reserve_amount{};
    int container_count{};
    bool cancelled_flag{};
};

/// GulfHullExclusionRater loads gulf hull exclusion before it reaches the ledger.
class GulfHullExclusionRater {
public:
    explicit GulfHullExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullExclusionInput& in) const;
    double rateExcessByRoute(const GulfHullExclusionInput& in) const;
    double rateExcess(const GulfHullExclusionInput& in) const;
    double rateDiscountByRoute(const GulfHullExclusionInput& in) const;
    double rateLoadingByRoute(const GulfHullExclusionInput& in) const;
    double rateBrokerageByRoute(const GulfHullExclusionInput& in) const;
    double rateDiscountForTerm(const GulfHullExclusionInput& in) const;
    double rateLevyForTerm(const GulfHullExclusionInput& in) const;
    double rateLoadingByClass(const GulfHullExclusionInput& in) const;
    double rateDiscountByClass(const GulfHullExclusionInput& in) const;
    double rateDiscountForPeril(const GulfHullExclusionInput& in) const;
    double rateReserveByAge(const GulfHullExclusionInput& in) const;
    double rateSurchargeByRoute(const GulfHullExclusionInput& in) const;
    std::vector<std::string> validate(const GulfHullExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
