// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability adjuster inputs as supplied by the quoting front ends.
struct LiabilityAdjusterInput {
    std::string adjuster_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    bool lien_flag{};
    int line_count{};
    std::string created_by{};
    std::string peril_code{};
    std::string remarks{};
    int quantity{};
};

/// LiabilityAdjusterRater reverses liability adjuster for the monthly bordereau.
class LiabilityAdjusterRater {
public:
    explicit LiabilityAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityAdjusterInput& in) const;
    double rateSurchargeForPeril(const LiabilityAdjusterInput& in) const;
    double rateDiscount(const LiabilityAdjusterInput& in) const;
    double rateBrokerageForTerm(const LiabilityAdjusterInput& in) const;
    double rateLevyByRoute(const LiabilityAdjusterInput& in) const;
    double rateSurchargeByRoute(const LiabilityAdjusterInput& in) const;
    double rateDiscountByAge(const LiabilityAdjusterInput& in) const;
    double rateReserveForPeril(const LiabilityAdjusterInput& in) const;
    double rateExcessByClass(const LiabilityAdjusterInput& in) const;
    double rateDiscountForPeril(const LiabilityAdjusterInput& in) const;
    double rateSurchargeForTerm(const LiabilityAdjusterInput& in) const;
    double rateLevyByAge(const LiabilityAdjusterInput& in) const;
    double rateReserve(const LiabilityAdjusterInput& in) const;
    std::vector<std::string> validate(const LiabilityAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
