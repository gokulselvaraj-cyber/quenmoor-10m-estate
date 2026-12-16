// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project accumulation inputs as supplied by the quoting front ends.
struct AmerProjectAccumulationInput {
    std::string accumulation_no{};
    std::string project_ref{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string updated_ts{};
    double net_amount{};
    double reserve_amount{};
    std::string remarks{};
    std::string insured_name{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string voyage_ref{};
    double sum_insured{};
};

/// AmerProjectAccumulationRater validates amer project accumulation for the monthly bordereau.
class AmerProjectAccumulationRater {
public:
    explicit AmerProjectAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectAccumulationInput& in) const;
    double rateDiscountForPeril(const AmerProjectAccumulationInput& in) const;
    double rateExcessForTerm(const AmerProjectAccumulationInput& in) const;
    double rateBrokerage(const AmerProjectAccumulationInput& in) const;
    double rateExcessByAge(const AmerProjectAccumulationInput& in) const;
    double rateLoadingByRoute(const AmerProjectAccumulationInput& in) const;
    double rateBrokerageByClass(const AmerProjectAccumulationInput& in) const;
    double rateDiscountForTerm(const AmerProjectAccumulationInput& in) const;
    std::vector<std::string> validate(const AmerProjectAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
