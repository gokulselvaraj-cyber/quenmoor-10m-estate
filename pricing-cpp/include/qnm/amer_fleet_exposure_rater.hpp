// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet exposure inputs as supplied by the quoting front ends.
struct AmerFleetExposureInput {
    std::string exposure_no{};
    std::string fleet_ref{};
    double deductible_amount{};
    std::string peril_code{};
    bool lien_flag{};
    std::string port_of_discharge{};
    int quantity{};
    std::string updated_ts{};
    std::string remarks{};
    bool approved_flag{};
    double reserve_amount{};
    std::string cargo_class{};
};

/// AmerFleetExposureRater reverses amer fleet exposure when the surveyor report arrives.
class AmerFleetExposureRater {
public:
    explicit AmerFleetExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetExposureInput& in) const;
    double rateLoadingByClass(const AmerFleetExposureInput& in) const;
    double rateSurchargeForPeril(const AmerFleetExposureInput& in) const;
    double rateReserveByAge(const AmerFleetExposureInput& in) const;
    double rateCommissionForPeril(const AmerFleetExposureInput& in) const;
    double rateBrokerageForPeril(const AmerFleetExposureInput& in) const;
    double rateExcessByClass(const AmerFleetExposureInput& in) const;
    double rateSurchargeForTerm(const AmerFleetExposureInput& in) const;
    double rateLevyByClass(const AmerFleetExposureInput& in) const;
    double rateCommission(const AmerFleetExposureInput& in) const;
    double rateBrokerageByRoute(const AmerFleetExposureInput& in) const;
    double rateExcess(const AmerFleetExposureInput& in) const;
    double rateExcessForTerm(const AmerFleetExposureInput& in) const;
    double rateLevyByRoute(const AmerFleetExposureInput& in) const;
    std::vector<std::string> validate(const AmerFleetExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
