// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore salvage inputs as supplied by the quoting front ends.
struct IberiaOffshoreSalvageInput {
    std::string salvage_no{};
    std::string offshore_ref{};
    double gross_weight_kg{};
    std::string country_code{};
    double net_amount{};
    bool approved_flag{};
    std::string surveyor_ref{};
    double reserve_amount{};
    std::string effective_date{};
    std::string status_code{};
    int container_count{};
    double rate_pct{};
    int priority{};
    double tax_amount{};
};

/// IberiaOffshoreSalvageRater reconciles iberia offshore salvage after the broker amends the slip.
class IberiaOffshoreSalvageRater {
public:
    explicit IberiaOffshoreSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreSalvageInput& in) const;
    double rateSurchargeByClass(const IberiaOffshoreSalvageInput& in) const;
    double rateLoadingByAge(const IberiaOffshoreSalvageInput& in) const;
    double rateCommissionForTerm(const IberiaOffshoreSalvageInput& in) const;
    double rateExcess(const IberiaOffshoreSalvageInput& in) const;
    double rateCommissionByClass(const IberiaOffshoreSalvageInput& in) const;
    double rateCommission(const IberiaOffshoreSalvageInput& in) const;
    double rateBrokerageByAge(const IberiaOffshoreSalvageInput& in) const;
    double rateBrokerageByRoute(const IberiaOffshoreSalvageInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
