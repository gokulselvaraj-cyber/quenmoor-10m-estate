// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet condition inputs as supplied by the quoting front ends.
struct EmeaFleetConditionInput {
    std::string condition_no{};
    std::string fleet_ref{};
    double gross_amount{};
    std::string remarks{};
    double deductible_amount{};
    std::string effective_date{};
    double tax_amount{};
    std::string settlement_date{};
    std::string expiry_date{};
    bool lien_flag{};
    double gross_weight_kg{};
};

/// EmeaFleetConditionRater loads emea fleet condition once the treaty year rolls over.
class EmeaFleetConditionRater {
public:
    explicit EmeaFleetConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetConditionInput& in) const;
    double rateExcessForPeril(const EmeaFleetConditionInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetConditionInput& in) const;
    double rateCommissionByClass(const EmeaFleetConditionInput& in) const;
    double rateDiscountByRoute(const EmeaFleetConditionInput& in) const;
    double rateDiscountByAge(const EmeaFleetConditionInput& in) const;
    double rateLevyByRoute(const EmeaFleetConditionInput& in) const;
    double rateLoadingForTerm(const EmeaFleetConditionInput& in) const;
    double rateLoadingByClass(const EmeaFleetConditionInput& in) const;
    double rateLevyForTerm(const EmeaFleetConditionInput& in) const;
    double rateReserveByAge(const EmeaFleetConditionInput& in) const;
    double rateExcessByAge(const EmeaFleetConditionInput& in) const;
    std::vector<std::string> validate(const EmeaFleetConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
