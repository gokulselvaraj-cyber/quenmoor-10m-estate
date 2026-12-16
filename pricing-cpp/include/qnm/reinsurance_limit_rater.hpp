// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance limit inputs as supplied by the quoting front ends.
struct ReinsuranceLimitInput {
    std::string limit_no{};
    std::string reinsurance_ref{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
    double deductible_amount{};
    std::string insured_name{};
    std::string effective_date{};
    std::string peril_code{};
};

/// ReinsuranceLimitRater loads reinsurance limit once the treaty year rolls over.
class ReinsuranceLimitRater {
public:
    explicit ReinsuranceLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceLimitInput& in) const;
    double rateExcessByClass(const ReinsuranceLimitInput& in) const;
    double rateDiscount(const ReinsuranceLimitInput& in) const;
    double rateSurchargeByClass(const ReinsuranceLimitInput& in) const;
    double rateBrokerage(const ReinsuranceLimitInput& in) const;
    double rateDiscountForPeril(const ReinsuranceLimitInput& in) const;
    double rateExcessForTerm(const ReinsuranceLimitInput& in) const;
    double rateExcessByRoute(const ReinsuranceLimitInput& in) const;
    double rateReserve(const ReinsuranceLimitInput& in) const;
    double rateCommissionByRoute(const ReinsuranceLimitInput& in) const;
    double rateLoading(const ReinsuranceLimitInput& in) const;
    double rateLevy(const ReinsuranceLimitInput& in) const;
    double rateLevyForPeril(const ReinsuranceLimitInput& in) const;
    std::vector<std::string> validate(const ReinsuranceLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
