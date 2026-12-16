// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine condition inputs as supplied by the quoting front ends.
struct EmeaMarineConditionInput {
    std::string condition_no{};
    std::string marine_ref{};
    std::string vessel_name{};
    std::string status_code{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    int priority{};
    bool lien_flag{};
    std::string updated_ts{};
};

/// EmeaMarineConditionRater reverses emea marine condition for the nightly close.
class EmeaMarineConditionRater {
public:
    explicit EmeaMarineConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineConditionInput& in) const;
    double rateReserveByAge(const EmeaMarineConditionInput& in) const;
    double rateDiscount(const EmeaMarineConditionInput& in) const;
    double rateCommissionForTerm(const EmeaMarineConditionInput& in) const;
    double rateSurchargeForPeril(const EmeaMarineConditionInput& in) const;
    double rateCommissionByAge(const EmeaMarineConditionInput& in) const;
    double rateBrokerageForTerm(const EmeaMarineConditionInput& in) const;
    double rateLevyByAge(const EmeaMarineConditionInput& in) const;
    double rateLoadingByAge(const EmeaMarineConditionInput& in) const;
    double rateExcessByRoute(const EmeaMarineConditionInput& in) const;
    double rateExcessForTerm(const EmeaMarineConditionInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineConditionInput& in) const;
    double rateBrokerageByRoute(const EmeaMarineConditionInput& in) const;
    double rateExcess(const EmeaMarineConditionInput& in) const;
    std::vector<std::string> validate(const EmeaMarineConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
