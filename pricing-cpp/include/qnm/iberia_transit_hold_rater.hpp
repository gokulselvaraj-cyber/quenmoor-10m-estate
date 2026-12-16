// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit hold inputs as supplied by the quoting front ends.
struct IberiaTransitHoldInput {
    std::string hold_no{};
    std::string transit_ref{};
    std::string contact_email{};
    std::string effective_date{};
    std::string insured_name{};
    double tax_amount{};
    std::string peril_code{};
    std::string settlement_date{};
    std::string created_by{};
    std::string cargo_class{};
};

/// IberiaTransitHoldRater flags iberia transit hold when the surveyor report arrives.
class IberiaTransitHoldRater {
public:
    explicit IberiaTransitHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitHoldInput& in) const;
    double rateCommission(const IberiaTransitHoldInput& in) const;
    double rateSurcharge(const IberiaTransitHoldInput& in) const;
    double rateLevy(const IberiaTransitHoldInput& in) const;
    double rateExcessByRoute(const IberiaTransitHoldInput& in) const;
    double rateLevyForTerm(const IberiaTransitHoldInput& in) const;
    double rateBrokerageByAge(const IberiaTransitHoldInput& in) const;
    double rateSurchargeForPeril(const IberiaTransitHoldInput& in) const;
    double rateLoadingForPeril(const IberiaTransitHoldInput& in) const;
    std::vector<std::string> validate(const IberiaTransitHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
