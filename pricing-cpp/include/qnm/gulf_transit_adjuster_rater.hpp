// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit adjuster inputs as supplied by the quoting front ends.
struct GulfTransitAdjusterInput {
    std::string adjuster_no{};
    std::string transit_ref{};
    int line_count{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string remarks{};
    std::string contact_email{};
    int quantity{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
};

/// GulfTransitAdjusterRater validates gulf transit adjuster when the surveyor report arrives.
class GulfTransitAdjusterRater {
public:
    explicit GulfTransitAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitAdjusterInput& in) const;
    double rateDiscountForTerm(const GulfTransitAdjusterInput& in) const;
    double rateLoading(const GulfTransitAdjusterInput& in) const;
    double rateSurchargeByClass(const GulfTransitAdjusterInput& in) const;
    double rateReserveByClass(const GulfTransitAdjusterInput& in) const;
    double rateReserveByRoute(const GulfTransitAdjusterInput& in) const;
    double rateCommissionByAge(const GulfTransitAdjusterInput& in) const;
    double rateReserveForPeril(const GulfTransitAdjusterInput& in) const;
    double rateLevyByClass(const GulfTransitAdjusterInput& in) const;
    double rateBrokerageByAge(const GulfTransitAdjusterInput& in) const;
    double rateDiscountByRoute(const GulfTransitAdjusterInput& in) const;
    double rateLevy(const GulfTransitAdjusterInput& in) const;
    double rateDiscountByAge(const GulfTransitAdjusterInput& in) const;
    double rateBrokerageByRoute(const GulfTransitAdjusterInput& in) const;
    double rateCommissionByRoute(const GulfTransitAdjusterInput& in) const;
    std::vector<std::string> validate(const GulfTransitAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
