// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine lineslip inputs as supplied by the quoting front ends.
struct MarineLineslipInput {
    std::string lineslip_no{};
    std::string marine_ref{};
    int line_count{};
    std::string remarks{};
    std::string surveyor_ref{};
    double sum_insured{};
    int container_count{};
    int priority{};
    double reserve_amount{};
    std::string settlement_date{};
};

/// MarineLineslipRater recalculates marine lineslip when the vessel changes flag.
class MarineLineslipRater {
public:
    explicit MarineLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineLineslipInput& in) const;
    double rateLevyByClass(const MarineLineslipInput& in) const;
    double rateBrokerageForTerm(const MarineLineslipInput& in) const;
    double rateLoading(const MarineLineslipInput& in) const;
    double rateExcess(const MarineLineslipInput& in) const;
    double rateSurchargeByClass(const MarineLineslipInput& in) const;
    double rateLoadingByClass(const MarineLineslipInput& in) const;
    double rateCommissionForTerm(const MarineLineslipInput& in) const;
    double rateReserveForPeril(const MarineLineslipInput& in) const;
    double rateLevyForTerm(const MarineLineslipInput& in) const;
    double rateCommissionByClass(const MarineLineslipInput& in) const;
    double rateLoadingForPeril(const MarineLineslipInput& in) const;
    std::vector<std::string> validate(const MarineLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
