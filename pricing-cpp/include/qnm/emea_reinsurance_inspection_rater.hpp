// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance inspection inputs as supplied by the quoting front ends.
struct EmeaReinsuranceInspectionInput {
    std::string inspection_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string vessel_name{};
    int priority{};
    std::string remarks{};
    double tax_amount{};
    std::string cargo_class{};
    std::string surveyor_ref{};
};

/// EmeaReinsuranceInspectionRater reverses emea reinsurance inspection ahead of the audit cut-off.
class EmeaReinsuranceInspectionRater {
public:
    explicit EmeaReinsuranceInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceInspectionInput& in) const;
    double rateDiscountForPeril(const EmeaReinsuranceInspectionInput& in) const;
    double rateCommissionByClass(const EmeaReinsuranceInspectionInput& in) const;
    double rateLevyByRoute(const EmeaReinsuranceInspectionInput& in) const;
    double rateReserveByAge(const EmeaReinsuranceInspectionInput& in) const;
    double rateExcessForTerm(const EmeaReinsuranceInspectionInput& in) const;
    double rateExcess(const EmeaReinsuranceInspectionInput& in) const;
    double rateReserveForPeril(const EmeaReinsuranceInspectionInput& in) const;
    double rateBrokerageForPeril(const EmeaReinsuranceInspectionInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
