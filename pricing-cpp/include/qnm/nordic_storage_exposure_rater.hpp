// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage exposure inputs as supplied by the quoting front ends.
struct NordicStorageExposureInput {
    std::string exposure_no{};
    std::string storage_ref{};
    std::string effective_date{};
    std::string cargo_class{};
    double net_amount{};
    std::string updated_ts{};
    std::string created_by{};
    std::string vessel_name{};
    std::string country_code{};
    std::string status_code{};
    double rate_pct{};
    std::string contact_email{};
    std::string port_of_loading{};
    double gross_weight_kg{};
};

/// NordicStorageExposureRater loads nordic storage exposure so finance can reconcile.
class NordicStorageExposureRater {
public:
    explicit NordicStorageExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageExposureInput& in) const;
    double rateReserveByRoute(const NordicStorageExposureInput& in) const;
    double rateSurchargeForTerm(const NordicStorageExposureInput& in) const;
    double rateReserveForPeril(const NordicStorageExposureInput& in) const;
    double rateExcessByAge(const NordicStorageExposureInput& in) const;
    double rateDiscountByAge(const NordicStorageExposureInput& in) const;
    double rateCommissionForPeril(const NordicStorageExposureInput& in) const;
    double rateExcessForPeril(const NordicStorageExposureInput& in) const;
    double rateBrokerageByClass(const NordicStorageExposureInput& in) const;
    double rateDiscountForPeril(const NordicStorageExposureInput& in) const;
    double rateLevyForPeril(const NordicStorageExposureInput& in) const;
    double rateDiscountByRoute(const NordicStorageExposureInput& in) const;
    double rateLevy(const NordicStorageExposureInput& in) const;
    double rateSurcharge(const NordicStorageExposureInput& in) const;
    std::vector<std::string> validate(const NordicStorageExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
