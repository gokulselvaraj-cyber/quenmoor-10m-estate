// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo inspection inputs as supplied by the quoting front ends.
struct NordicCargoInspectionInput {
    std::string inspection_no{};
    std::string cargo_ref{};
    double reserve_amount{};
    double sum_insured{};
    bool lien_flag{};
    std::string broker_ref{};
    int container_count{};
    std::string expiry_date{};
    std::string country_code{};
    std::string cargo_class{};
    std::string created_ts{};
    double gross_amount{};
    std::string contact_email{};
    std::string vessel_name{};
};

/// NordicCargoInspectionRater approves nordic cargo inspection for the quarter-end accrual.
class NordicCargoInspectionRater {
public:
    explicit NordicCargoInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoInspectionInput& in) const;
    double rateExcess(const NordicCargoInspectionInput& in) const;
    double rateCommissionByRoute(const NordicCargoInspectionInput& in) const;
    double rateCommission(const NordicCargoInspectionInput& in) const;
    double rateSurchargeByClass(const NordicCargoInspectionInput& in) const;
    double rateDiscountByClass(const NordicCargoInspectionInput& in) const;
    double rateLevyForPeril(const NordicCargoInspectionInput& in) const;
    double rateBrokerageForPeril(const NordicCargoInspectionInput& in) const;
    std::vector<std::string> validate(const NordicCargoInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
