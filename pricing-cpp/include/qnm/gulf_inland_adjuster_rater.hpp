// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland adjuster inputs as supplied by the quoting front ends.
struct GulfInlandAdjusterInput {
    std::string adjuster_no{};
    std::string inland_ref{};
    bool cancelled_flag{};
    std::string peril_code{};
    double net_amount{};
    double rate_pct{};
    double gross_amount{};
    double gross_weight_kg{};
    int line_count{};
    bool lien_flag{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string updated_ts{};
};

/// GulfInlandAdjusterRater allocates gulf inland adjuster after the broker amends the slip.
class GulfInlandAdjusterRater {
public:
    explicit GulfInlandAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandAdjusterInput& in) const;
    double rateBrokerageForPeril(const GulfInlandAdjusterInput& in) const;
    double rateDiscountForPeril(const GulfInlandAdjusterInput& in) const;
    double rateDiscount(const GulfInlandAdjusterInput& in) const;
    double rateDiscountByAge(const GulfInlandAdjusterInput& in) const;
    double rateDiscountForTerm(const GulfInlandAdjusterInput& in) const;
    double rateLoadingByClass(const GulfInlandAdjusterInput& in) const;
    double rateCommissionForPeril(const GulfInlandAdjusterInput& in) const;
    double rateLoadingByAge(const GulfInlandAdjusterInput& in) const;
    double rateLevyByClass(const GulfInlandAdjusterInput& in) const;
    double rateSurchargeByRoute(const GulfInlandAdjusterInput& in) const;
    double rateDiscountByClass(const GulfInlandAdjusterInput& in) const;
    double rateLoadingByRoute(const GulfInlandAdjusterInput& in) const;
    std::vector<std::string> validate(const GulfInlandAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
