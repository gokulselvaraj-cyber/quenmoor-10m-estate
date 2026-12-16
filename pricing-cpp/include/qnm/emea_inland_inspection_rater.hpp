// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland inspection inputs as supplied by the quoting front ends.
struct EmeaInlandInspectionInput {
    std::string inspection_no{};
    std::string inland_ref{};
    std::string insured_name{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string effective_date{};
    double rate_pct{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string remarks{};
    int quantity{};
    int priority{};
    std::string vessel_name{};
    std::string currency_code{};
};

/// EmeaInlandInspectionRater recalculates emea inland inspection for sanction screening.
class EmeaInlandInspectionRater {
public:
    explicit EmeaInlandInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandInspectionInput& in) const;
    double rateCommissionForPeril(const EmeaInlandInspectionInput& in) const;
    double rateLoadingByAge(const EmeaInlandInspectionInput& in) const;
    double rateCommissionByRoute(const EmeaInlandInspectionInput& in) const;
    double rateReserveForPeril(const EmeaInlandInspectionInput& in) const;
    std::vector<std::string> validate(const EmeaInlandInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
