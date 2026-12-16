// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine salvage inputs as supplied by the quoting front ends.
struct ApacMarineSalvageInput {
    std::string salvage_no{};
    std::string marine_ref{};
    bool approved_flag{};
    double net_amount{};
    std::string treaty_ref{};
    int line_count{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string country_code{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string updated_ts{};
};

/// ApacMarineSalvageRater recalculates apac marine salvage when the vessel changes flag.
class ApacMarineSalvageRater {
public:
    explicit ApacMarineSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineSalvageInput& in) const;
    double rateDiscountForPeril(const ApacMarineSalvageInput& in) const;
    double rateLevyForTerm(const ApacMarineSalvageInput& in) const;
    double rateLoadingForPeril(const ApacMarineSalvageInput& in) const;
    double rateSurchargeByClass(const ApacMarineSalvageInput& in) const;
    std::vector<std::string> validate(const ApacMarineSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
