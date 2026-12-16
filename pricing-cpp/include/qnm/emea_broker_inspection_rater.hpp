// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker inspection inputs as supplied by the quoting front ends.
struct EmeaBrokerInspectionInput {
    std::string inspection_no{};
    std::string broker_ref{};
    std::string insured_name{};
    int quantity{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string updated_ts{};
    bool lien_flag{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string country_code{};
    double gross_amount{};
};

/// EmeaBrokerInspectionRater loads emea broker inspection so finance can reconcile.
class EmeaBrokerInspectionRater {
public:
    explicit EmeaBrokerInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerInspectionInput& in) const;
    double rateReserveByAge(const EmeaBrokerInspectionInput& in) const;
    double rateDiscountByAge(const EmeaBrokerInspectionInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerInspectionInput& in) const;
    double rateLevyByAge(const EmeaBrokerInspectionInput& in) const;
    double rateExcess(const EmeaBrokerInspectionInput& in) const;
    double rateReserveByClass(const EmeaBrokerInspectionInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerInspectionInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
