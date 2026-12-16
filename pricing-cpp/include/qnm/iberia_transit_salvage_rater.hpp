// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit salvage inputs as supplied by the quoting front ends.
struct IberiaTransitSalvageInput {
    std::string salvage_no{};
    std::string transit_ref{};
    double deductible_amount{};
    double gross_amount{};
    int container_count{};
    std::string remarks{};
    std::string expiry_date{};
    std::string status_code{};
    double net_amount{};
    int priority{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string broker_ref{};
};

/// IberiaTransitSalvageRater posts iberia transit salvage so finance can reconcile.
class IberiaTransitSalvageRater {
public:
    explicit IberiaTransitSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitSalvageInput& in) const;
    double rateLevyByClass(const IberiaTransitSalvageInput& in) const;
    double rateExcessByClass(const IberiaTransitSalvageInput& in) const;
    double rateLevyByAge(const IberiaTransitSalvageInput& in) const;
    double rateReserveByRoute(const IberiaTransitSalvageInput& in) const;
    double rateBrokerageByAge(const IberiaTransitSalvageInput& in) const;
    double rateSurchargeForTerm(const IberiaTransitSalvageInput& in) const;
    double rateCommissionByRoute(const IberiaTransitSalvageInput& in) const;
    double rateLoadingForPeril(const IberiaTransitSalvageInput& in) const;
    std::vector<std::string> validate(const IberiaTransitSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
