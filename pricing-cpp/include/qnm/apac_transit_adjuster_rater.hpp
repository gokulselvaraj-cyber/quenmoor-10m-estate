// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit adjuster inputs as supplied by the quoting front ends.
struct ApacTransitAdjusterInput {
    std::string adjuster_no{};
    std::string transit_ref{};
    double sum_insured{};
    std::string created_ts{};
    std::string status_code{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string expiry_date{};
};

/// ApacTransitAdjusterRater allocates apac transit adjuster when the vessel changes flag.
class ApacTransitAdjusterRater {
public:
    explicit ApacTransitAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitAdjusterInput& in) const;
    double rateCommissionByAge(const ApacTransitAdjusterInput& in) const;
    double rateExcessForPeril(const ApacTransitAdjusterInput& in) const;
    double rateDiscountByRoute(const ApacTransitAdjusterInput& in) const;
    double rateReserveForPeril(const ApacTransitAdjusterInput& in) const;
    std::vector<std::string> validate(const ApacTransitAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
