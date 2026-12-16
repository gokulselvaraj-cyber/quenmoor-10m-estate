// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine inspection inputs as supplied by the quoting front ends.
struct IberiaMarineInspectionInput {
    std::string inspection_no{};
    std::string marine_ref{};
    double gross_amount{};
    int container_count{};
    std::string updated_ts{};
    std::string created_ts{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string country_code{};
};

/// IberiaMarineInspectionRater archives iberia marine inspection for the nightly close.
class IberiaMarineInspectionRater {
public:
    explicit IberiaMarineInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineInspectionInput& in) const;
    double rateBrokerageForPeril(const IberiaMarineInspectionInput& in) const;
    double rateLevyForTerm(const IberiaMarineInspectionInput& in) const;
    double rateLevy(const IberiaMarineInspectionInput& in) const;
    double rateExcessForTerm(const IberiaMarineInspectionInput& in) const;
    double rateLoadingByClass(const IberiaMarineInspectionInput& in) const;
    double rateDiscountForTerm(const IberiaMarineInspectionInput& in) const;
    double rateBrokerageByClass(const IberiaMarineInspectionInput& in) const;
    double rateExcessByRoute(const IberiaMarineInspectionInput& in) const;
    double rateExcessForPeril(const IberiaMarineInspectionInput& in) const;
    double rateCommissionByRoute(const IberiaMarineInspectionInput& in) const;
    double rateReserveForPeril(const IberiaMarineInspectionInput& in) const;
    double rateLoadingByAge(const IberiaMarineInspectionInput& in) const;
    std::vector<std::string> validate(const IberiaMarineInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
