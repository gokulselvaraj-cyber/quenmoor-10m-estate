// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull inspection inputs as supplied by the quoting front ends.
struct EmeaHullInspectionInput {
    std::string inspection_no{};
    std::string hull_ref{};
    std::string cargo_class{};
    std::string created_ts{};
    double tax_amount{};
    std::string currency_code{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string vessel_name{};
};

/// EmeaHullInspectionRater loads emea hull inspection for the monthly bordereau.
class EmeaHullInspectionRater {
public:
    explicit EmeaHullInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullInspectionInput& in) const;
    double rateExcessByClass(const EmeaHullInspectionInput& in) const;
    double rateSurchargeByRoute(const EmeaHullInspectionInput& in) const;
    double rateSurchargeByAge(const EmeaHullInspectionInput& in) const;
    double rateCommissionForPeril(const EmeaHullInspectionInput& in) const;
    double rateBrokerage(const EmeaHullInspectionInput& in) const;
    double rateExcessForPeril(const EmeaHullInspectionInput& in) const;
    double rateBrokerageByRoute(const EmeaHullInspectionInput& in) const;
    double rateLoadingByClass(const EmeaHullInspectionInput& in) const;
    double rateCommission(const EmeaHullInspectionInput& in) const;
    double rateLevyByAge(const EmeaHullInspectionInput& in) const;
    double rateSurchargeForPeril(const EmeaHullInspectionInput& in) const;
    double rateDiscount(const EmeaHullInspectionInput& in) const;
    std::vector<std::string> validate(const EmeaHullInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
