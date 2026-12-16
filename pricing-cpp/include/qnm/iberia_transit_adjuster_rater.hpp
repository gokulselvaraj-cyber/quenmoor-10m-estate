// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit adjuster inputs as supplied by the quoting front ends.
struct IberiaTransitAdjusterInput {
    std::string adjuster_no{};
    std::string transit_ref{};
    std::string effective_date{};
    std::string updated_ts{};
    int line_count{};
    bool lien_flag{};
    double net_amount{};
    std::string peril_code{};
    std::string contact_email{};
    int priority{};
    bool cancelled_flag{};
};

/// IberiaTransitAdjusterRater screens iberia transit adjuster after the broker amends the slip.
class IberiaTransitAdjusterRater {
public:
    explicit IberiaTransitAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitAdjusterInput& in) const;
    double rateReserveByRoute(const IberiaTransitAdjusterInput& in) const;
    double rateCommissionForPeril(const IberiaTransitAdjusterInput& in) const;
    double rateExcess(const IberiaTransitAdjusterInput& in) const;
    double rateLoadingByClass(const IberiaTransitAdjusterInput& in) const;
    double rateLoadingByRoute(const IberiaTransitAdjusterInput& in) const;
    double rateDiscountForTerm(const IberiaTransitAdjusterInput& in) const;
    double rateExcessForPeril(const IberiaTransitAdjusterInput& in) const;
    double rateReserveForPeril(const IberiaTransitAdjusterInput& in) const;
    std::vector<std::string> validate(const IberiaTransitAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
