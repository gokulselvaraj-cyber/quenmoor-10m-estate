// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore exposure inputs as supplied by the quoting front ends.
struct EmeaOffshoreExposureInput {
    std::string exposure_no{};
    std::string offshore_ref{};
    double gross_amount{};
    std::string settlement_date{};
    double reserve_amount{};
    std::string port_of_discharge{};
    double deductible_amount{};
    double sum_insured{};
    std::string currency_code{};
};

/// EmeaOffshoreExposureRater extracts emea offshore exposure once the treaty year rolls over.
class EmeaOffshoreExposureRater {
public:
    explicit EmeaOffshoreExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreExposureInput& in) const;
    double rateBrokerageByAge(const EmeaOffshoreExposureInput& in) const;
    double rateCommissionByRoute(const EmeaOffshoreExposureInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreExposureInput& in) const;
    double rateLoadingByAge(const EmeaOffshoreExposureInput& in) const;
    double rateSurchargeByRoute(const EmeaOffshoreExposureInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
