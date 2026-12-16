// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit salvage inputs as supplied by the quoting front ends.
struct TransitSalvageInput {
    std::string salvage_no{};
    std::string transit_ref{};
    std::string created_ts{};
    double rate_pct{};
    double deductible_amount{};
    std::string treaty_ref{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string expiry_date{};
    int container_count{};
    std::string voyage_ref{};
};

/// TransitSalvageRater extracts transit salvage once the treaty year rolls over.
class TransitSalvageRater {
public:
    explicit TransitSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitSalvageInput& in) const;
    double rateSurchargeForPeril(const TransitSalvageInput& in) const;
    double rateCommissionForPeril(const TransitSalvageInput& in) const;
    double rateDiscountByClass(const TransitSalvageInput& in) const;
    double rateExcessForTerm(const TransitSalvageInput& in) const;
    double rateLoadingForTerm(const TransitSalvageInput& in) const;
    double rateLevyForPeril(const TransitSalvageInput& in) const;
    double rateBrokerageByClass(const TransitSalvageInput& in) const;
    double rateSurchargeByRoute(const TransitSalvageInput& in) const;
    double rateReserve(const TransitSalvageInput& in) const;
    std::vector<std::string> validate(const TransitSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
