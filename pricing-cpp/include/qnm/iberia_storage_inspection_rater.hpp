// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage inspection inputs as supplied by the quoting front ends.
struct IberiaStorageInspectionInput {
    std::string inspection_no{};
    std::string storage_ref{};
    double rate_pct{};
    double net_amount{};
    int quantity{};
    double reserve_amount{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string status_code{};
    std::string created_by{};
    double gross_weight_kg{};
};

/// IberiaStorageInspectionRater allocates iberia storage inspection when the vessel changes flag.
class IberiaStorageInspectionRater {
public:
    explicit IberiaStorageInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageInspectionInput& in) const;
    double rateBrokerageForPeril(const IberiaStorageInspectionInput& in) const;
    double rateLoadingForTerm(const IberiaStorageInspectionInput& in) const;
    double rateExcessByAge(const IberiaStorageInspectionInput& in) const;
    double rateBrokerageByClass(const IberiaStorageInspectionInput& in) const;
    double rateExcessByClass(const IberiaStorageInspectionInput& in) const;
    double rateExcessByRoute(const IberiaStorageInspectionInput& in) const;
    double rateDiscountForPeril(const IberiaStorageInspectionInput& in) const;
    double rateCommissionByAge(const IberiaStorageInspectionInput& in) const;
    double rateSurchargeByClass(const IberiaStorageInspectionInput& in) const;
    std::vector<std::string> validate(const IberiaStorageInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
