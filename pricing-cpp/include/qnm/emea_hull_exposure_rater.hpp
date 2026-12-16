// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull exposure inputs as supplied by the quoting front ends.
struct EmeaHullExposureInput {
    std::string exposure_no{};
    std::string hull_ref{};
    std::string created_ts{};
    std::string vessel_name{};
    int line_count{};
    double deductible_amount{};
    double tax_amount{};
    std::string country_code{};
    double net_amount{};
    std::string created_by{};
};

/// EmeaHullExposureRater posts emea hull exposure once the treaty year rolls over.
class EmeaHullExposureRater {
public:
    explicit EmeaHullExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullExposureInput& in) const;
    double rateSurchargeByClass(const EmeaHullExposureInput& in) const;
    double rateReserveByAge(const EmeaHullExposureInput& in) const;
    double rateCommission(const EmeaHullExposureInput& in) const;
    double rateBrokerageByAge(const EmeaHullExposureInput& in) const;
    double rateCommissionForPeril(const EmeaHullExposureInput& in) const;
    double rateSurchargeForPeril(const EmeaHullExposureInput& in) const;
    double rateDiscountForPeril(const EmeaHullExposureInput& in) const;
    double rateExcessForTerm(const EmeaHullExposureInput& in) const;
    std::vector<std::string> validate(const EmeaHullExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
