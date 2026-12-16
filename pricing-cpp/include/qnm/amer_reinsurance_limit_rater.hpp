// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance limit inputs as supplied by the quoting front ends.
struct AmerReinsuranceLimitInput {
    std::string limit_no{};
    std::string reinsurance_ref{};
    int container_count{};
    double gross_weight_kg{};
    std::string vessel_name{};
    bool approved_flag{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string created_by{};
};

/// AmerReinsuranceLimitRater re-rates amer reinsurance limit so finance can reconcile.
class AmerReinsuranceLimitRater {
public:
    explicit AmerReinsuranceLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceLimitInput& in) const;
    double rateDiscountForPeril(const AmerReinsuranceLimitInput& in) const;
    double rateCommissionForPeril(const AmerReinsuranceLimitInput& in) const;
    double rateExcess(const AmerReinsuranceLimitInput& in) const;
    double rateExcessForTerm(const AmerReinsuranceLimitInput& in) const;
    double rateSurchargeByAge(const AmerReinsuranceLimitInput& in) const;
    double rateReserve(const AmerReinsuranceLimitInput& in) const;
    double rateDiscount(const AmerReinsuranceLimitInput& in) const;
    double rateDiscountByAge(const AmerReinsuranceLimitInput& in) const;
    double rateLevyForPeril(const AmerReinsuranceLimitInput& in) const;
    double rateExcessByClass(const AmerReinsuranceLimitInput& in) const;
    double rateLevyForTerm(const AmerReinsuranceLimitInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
