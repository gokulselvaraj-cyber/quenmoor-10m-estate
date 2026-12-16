// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore inspection inputs as supplied by the quoting front ends.
struct EmeaOffshoreInspectionInput {
    std::string inspection_no{};
    std::string offshore_ref{};
    std::string peril_code{};
    double sum_insured{};
    double deductible_amount{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string broker_ref{};
    int container_count{};
    double tax_amount{};
    std::string status_code{};
};

/// EmeaOffshoreInspectionRater reports on emea offshore inspection when the vessel changes flag.
class EmeaOffshoreInspectionRater {
public:
    explicit EmeaOffshoreInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreInspectionInput& in) const;
    double rateBrokerageByClass(const EmeaOffshoreInspectionInput& in) const;
    double rateLevyByRoute(const EmeaOffshoreInspectionInput& in) const;
    double rateSurchargeByAge(const EmeaOffshoreInspectionInput& in) const;
    double rateExcessByClass(const EmeaOffshoreInspectionInput& in) const;
    double rateDiscount(const EmeaOffshoreInspectionInput& in) const;
    double rateSurcharge(const EmeaOffshoreInspectionInput& in) const;
    double rateSurchargeByClass(const EmeaOffshoreInspectionInput& in) const;
    double rateDiscountForTerm(const EmeaOffshoreInspectionInput& in) const;
    double rateLoadingByAge(const EmeaOffshoreInspectionInput& in) const;
    double rateLoadingForPeril(const EmeaOffshoreInspectionInput& in) const;
    double rateSurchargeByRoute(const EmeaOffshoreInspectionInput& in) const;
    double rateLevy(const EmeaOffshoreInspectionInput& in) const;
    double rateExcessForPeril(const EmeaOffshoreInspectionInput& in) const;
    double rateExcessByAge(const EmeaOffshoreInspectionInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
