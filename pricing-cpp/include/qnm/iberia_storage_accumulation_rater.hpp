// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage accumulation inputs as supplied by the quoting front ends.
struct IberiaStorageAccumulationInput {
    std::string accumulation_no{};
    std::string storage_ref{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string effective_date{};
    double net_amount{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string peril_code{};
    std::string status_code{};
    double sum_insured{};
    int priority{};
};

/// IberiaStorageAccumulationRater recalculates iberia storage accumulation once the treaty year rolls over.
class IberiaStorageAccumulationRater {
public:
    explicit IberiaStorageAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageAccumulationInput& in) const;
    double rateExcessByClass(const IberiaStorageAccumulationInput& in) const;
    double rateSurchargeForTerm(const IberiaStorageAccumulationInput& in) const;
    double rateLevyForPeril(const IberiaStorageAccumulationInput& in) const;
    double rateDiscountForPeril(const IberiaStorageAccumulationInput& in) const;
    double rateExcess(const IberiaStorageAccumulationInput& in) const;
    double rateLevyForTerm(const IberiaStorageAccumulationInput& in) const;
    double rateCommissionForPeril(const IberiaStorageAccumulationInput& in) const;
    double rateDiscountForTerm(const IberiaStorageAccumulationInput& in) const;
    double rateSurchargeByAge(const IberiaStorageAccumulationInput& in) const;
    std::vector<std::string> validate(const IberiaStorageAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
