// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit adjuster inputs as supplied by the quoting front ends.
struct EmeaTransitAdjusterInput {
    std::string adjuster_no{};
    std::string transit_ref{};
    bool lien_flag{};
    std::string cargo_class{};
    double net_amount{};
    int container_count{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string status_code{};
    std::string port_of_loading{};
};

/// EmeaTransitAdjusterRater posts emea transit adjuster after the broker amends the slip.
class EmeaTransitAdjusterRater {
public:
    explicit EmeaTransitAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitAdjusterInput& in) const;
    double rateLevyByRoute(const EmeaTransitAdjusterInput& in) const;
    double rateCommissionForPeril(const EmeaTransitAdjusterInput& in) const;
    double rateReserveByAge(const EmeaTransitAdjusterInput& in) const;
    double rateExcess(const EmeaTransitAdjusterInput& in) const;
    double rateDiscountForTerm(const EmeaTransitAdjusterInput& in) const;
    double rateExcessForTerm(const EmeaTransitAdjusterInput& in) const;
    double rateLevyByClass(const EmeaTransitAdjusterInput& in) const;
    double rateDiscount(const EmeaTransitAdjusterInput& in) const;
    double rateExcessByRoute(const EmeaTransitAdjusterInput& in) const;
    double rateSurcharge(const EmeaTransitAdjusterInput& in) const;
    double rateDiscountForPeril(const EmeaTransitAdjusterInput& in) const;
    std::vector<std::string> validate(const EmeaTransitAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
