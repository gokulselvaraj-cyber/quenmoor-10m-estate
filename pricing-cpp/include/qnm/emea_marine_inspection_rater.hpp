// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine inspection inputs as supplied by the quoting front ends.
struct EmeaMarineInspectionInput {
    std::string inspection_no{};
    std::string marine_ref{};
    int container_count{};
    std::string contact_email{};
    double rate_pct{};
    bool approved_flag{};
    double deductible_amount{};
    std::string peril_code{};
    std::string vessel_name{};
    double gross_weight_kg{};
};

/// EmeaMarineInspectionRater loads emea marine inspection for the claims handler queue.
class EmeaMarineInspectionRater {
public:
    explicit EmeaMarineInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineInspectionInput& in) const;
    double rateLevyForTerm(const EmeaMarineInspectionInput& in) const;
    double rateBrokerageByAge(const EmeaMarineInspectionInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineInspectionInput& in) const;
    double rateCommissionForPeril(const EmeaMarineInspectionInput& in) const;
    double rateBrokerageByClass(const EmeaMarineInspectionInput& in) const;
    double rateReserveByClass(const EmeaMarineInspectionInput& in) const;
    double rateReserveForTerm(const EmeaMarineInspectionInput& in) const;
    double rateSurchargeByAge(const EmeaMarineInspectionInput& in) const;
    double rateLoading(const EmeaMarineInspectionInput& in) const;
    double rateDiscountByClass(const EmeaMarineInspectionInput& in) const;
    double rateLevyByRoute(const EmeaMarineInspectionInput& in) const;
    std::vector<std::string> validate(const EmeaMarineInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
