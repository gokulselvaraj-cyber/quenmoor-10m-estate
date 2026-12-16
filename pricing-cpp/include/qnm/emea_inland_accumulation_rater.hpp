// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland accumulation inputs as supplied by the quoting front ends.
struct EmeaInlandAccumulationInput {
    std::string accumulation_no{};
    std::string inland_ref{};
    double reserve_amount{};
    bool lien_flag{};
    std::string broker_ref{};
    int quantity{};
    double sum_insured{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string created_by{};
    double gross_weight_kg{};
};

/// EmeaInlandAccumulationRater recalculates emea inland accumulation when the surveyor report arrives.
class EmeaInlandAccumulationRater {
public:
    explicit EmeaInlandAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandAccumulationInput& in) const;
    double rateBrokerageForTerm(const EmeaInlandAccumulationInput& in) const;
    double rateBrokerageByClass(const EmeaInlandAccumulationInput& in) const;
    double rateDiscountByRoute(const EmeaInlandAccumulationInput& in) const;
    double rateExcessForPeril(const EmeaInlandAccumulationInput& in) const;
    double rateReserveForPeril(const EmeaInlandAccumulationInput& in) const;
    double rateLevyByRoute(const EmeaInlandAccumulationInput& in) const;
    double rateReserveByClass(const EmeaInlandAccumulationInput& in) const;
    double rateDiscountByAge(const EmeaInlandAccumulationInput& in) const;
    double rateLevyForTerm(const EmeaInlandAccumulationInput& in) const;
    double rateLoadingForTerm(const EmeaInlandAccumulationInput& in) const;
    double rateBrokerageByAge(const EmeaInlandAccumulationInput& in) const;
    std::vector<std::string> validate(const EmeaInlandAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
