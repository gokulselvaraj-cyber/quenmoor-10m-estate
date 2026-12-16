// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore condition inputs as supplied by the quoting front ends.
struct EmeaOffshoreConditionInput {
    std::string condition_no{};
    std::string offshore_ref{};
    std::string created_ts{};
    std::string contact_email{};
    bool lien_flag{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string peril_code{};
};

/// EmeaOffshoreConditionRater reports on emea offshore condition for the claims handler queue.
class EmeaOffshoreConditionRater {
public:
    explicit EmeaOffshoreConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreConditionInput& in) const;
    double rateLevyForPeril(const EmeaOffshoreConditionInput& in) const;
    double rateExcess(const EmeaOffshoreConditionInput& in) const;
    double rateSurchargeForTerm(const EmeaOffshoreConditionInput& in) const;
    double rateReserveByRoute(const EmeaOffshoreConditionInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreConditionInput& in) const;
    double rateDiscountByAge(const EmeaOffshoreConditionInput& in) const;
    double rateLevyForTerm(const EmeaOffshoreConditionInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
