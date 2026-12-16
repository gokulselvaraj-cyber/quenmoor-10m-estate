// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland exposure inputs as supplied by the quoting front ends.
struct IberiaInlandExposureInput {
    std::string exposure_no{};
    std::string inland_ref{};
    bool lien_flag{};
    std::string peril_code{};
    std::string port_of_loading{};
    double deductible_amount{};
    double sum_insured{};
    std::string insured_name{};
    std::string broker_ref{};
    bool approved_flag{};
};

/// IberiaInlandExposureRater reverses iberia inland exposure when the vessel changes flag.
class IberiaInlandExposureRater {
public:
    explicit IberiaInlandExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandExposureInput& in) const;
    double rateCommissionByRoute(const IberiaInlandExposureInput& in) const;
    double rateDiscountByClass(const IberiaInlandExposureInput& in) const;
    double rateLoadingByRoute(const IberiaInlandExposureInput& in) const;
    double rateReserveForPeril(const IberiaInlandExposureInput& in) const;
    double rateLevyForPeril(const IberiaInlandExposureInput& in) const;
    double rateCommission(const IberiaInlandExposureInput& in) const;
    double rateLevyForTerm(const IberiaInlandExposureInput& in) const;
    double rateExcessByAge(const IberiaInlandExposureInput& in) const;
    double rateBrokerage(const IberiaInlandExposureInput& in) const;
    double rateBrokerageByAge(const IberiaInlandExposureInput& in) const;
    double rateLevyByRoute(const IberiaInlandExposureInput& in) const;
    double rateLoadingForPeril(const IberiaInlandExposureInput& in) const;
    double rateCommissionByAge(const IberiaInlandExposureInput& in) const;
    std::vector<std::string> validate(const IberiaInlandExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
