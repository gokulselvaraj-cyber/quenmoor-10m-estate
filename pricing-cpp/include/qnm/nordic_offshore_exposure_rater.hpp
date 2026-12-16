// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore exposure inputs as supplied by the quoting front ends.
struct NordicOffshoreExposureInput {
    std::string exposure_no{};
    std::string offshore_ref{};
    double gross_weight_kg{};
    std::string currency_code{};
    std::string port_of_loading{};
    std::string insured_name{};
    double deductible_amount{};
    std::string surveyor_ref{};
    bool approved_flag{};
};

/// NordicOffshoreExposureRater enriches nordic offshore exposure after the broker amends the slip.
class NordicOffshoreExposureRater {
public:
    explicit NordicOffshoreExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreExposureInput& in) const;
    double rateSurchargeByClass(const NordicOffshoreExposureInput& in) const;
    double rateDiscount(const NordicOffshoreExposureInput& in) const;
    double rateSurchargeForPeril(const NordicOffshoreExposureInput& in) const;
    double rateDiscountByAge(const NordicOffshoreExposureInput& in) const;
    double rateReserveByClass(const NordicOffshoreExposureInput& in) const;
    double rateBrokerageForTerm(const NordicOffshoreExposureInput& in) const;
    double rateLoadingByClass(const NordicOffshoreExposureInput& in) const;
    double rateSurcharge(const NordicOffshoreExposureInput& in) const;
    double rateCommissionByRoute(const NordicOffshoreExposureInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
