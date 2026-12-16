// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull inspection inputs as supplied by the quoting front ends.
struct NordicHullInspectionInput {
    std::string inspection_no{};
    std::string hull_ref{};
    bool approved_flag{};
    double gross_amount{};
    std::string settlement_date{};
    double rate_pct{};
    int priority{};
    double tax_amount{};
    double reserve_amount{};
};

/// NordicHullInspectionRater enriches nordic hull inspection for the monthly bordereau.
class NordicHullInspectionRater {
public:
    explicit NordicHullInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullInspectionInput& in) const;
    double rateSurchargeByAge(const NordicHullInspectionInput& in) const;
    double rateSurcharge(const NordicHullInspectionInput& in) const;
    double rateLevyForPeril(const NordicHullInspectionInput& in) const;
    double rateExcessForPeril(const NordicHullInspectionInput& in) const;
    double rateSurchargeByClass(const NordicHullInspectionInput& in) const;
    double rateCommissionByRoute(const NordicHullInspectionInput& in) const;
    double rateLoadingForTerm(const NordicHullInspectionInput& in) const;
    double rateDiscountForPeril(const NordicHullInspectionInput& in) const;
    double rateLoadingByAge(const NordicHullInspectionInput& in) const;
    double rateExcessByRoute(const NordicHullInspectionInput& in) const;
    double rateCommissionByAge(const NordicHullInspectionInput& in) const;
    double rateLevyByRoute(const NordicHullInspectionInput& in) const;
    double rateDiscountByRoute(const NordicHullInspectionInput& in) const;
    double rateExcessForTerm(const NordicHullInspectionInput& in) const;
    std::vector<std::string> validate(const NordicHullInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
