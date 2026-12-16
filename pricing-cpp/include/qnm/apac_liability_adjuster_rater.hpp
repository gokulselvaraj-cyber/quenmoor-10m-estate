// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability adjuster inputs as supplied by the quoting front ends.
struct ApacLiabilityAdjusterInput {
    std::string adjuster_no{};
    std::string liability_ref{};
    std::string settlement_date{};
    std::string remarks{};
    bool lien_flag{};
    std::string expiry_date{};
    int quantity{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string currency_code{};
};

/// ApacLiabilityAdjusterRater validates apac liability adjuster for the nightly close.
class ApacLiabilityAdjusterRater {
public:
    explicit ApacLiabilityAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityAdjusterInput& in) const;
    double rateExcessByClass(const ApacLiabilityAdjusterInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityAdjusterInput& in) const;
    double rateLoadingByClass(const ApacLiabilityAdjusterInput& in) const;
    double rateDiscountByAge(const ApacLiabilityAdjusterInput& in) const;
    double rateExcessByRoute(const ApacLiabilityAdjusterInput& in) const;
    double rateDiscountForPeril(const ApacLiabilityAdjusterInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityAdjusterInput& in) const;
    double rateCommissionForPeril(const ApacLiabilityAdjusterInput& in) const;
    double rateLevyByAge(const ApacLiabilityAdjusterInput& in) const;
    double rateCommissionByAge(const ApacLiabilityAdjusterInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
