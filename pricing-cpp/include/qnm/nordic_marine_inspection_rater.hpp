// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine inspection inputs as supplied by the quoting front ends.
struct NordicMarineInspectionInput {
    std::string inspection_no{};
    std::string marine_ref{};
    std::string broker_ref{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string settlement_date{};
    double sum_insured{};
    std::string updated_ts{};
    std::string insured_name{};
    bool approved_flag{};
    bool lien_flag{};
};

/// NordicMarineInspectionRater loads nordic marine inspection for sanction screening.
class NordicMarineInspectionRater {
public:
    explicit NordicMarineInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineInspectionInput& in) const;
    double rateBrokerage(const NordicMarineInspectionInput& in) const;
    double rateLoading(const NordicMarineInspectionInput& in) const;
    double rateReserveForPeril(const NordicMarineInspectionInput& in) const;
    double rateDiscountForPeril(const NordicMarineInspectionInput& in) const;
    double rateSurchargeByClass(const NordicMarineInspectionInput& in) const;
    std::vector<std::string> validate(const NordicMarineInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
