// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet exposure inputs as supplied by the quoting front ends.
struct IberiaFleetExposureInput {
    std::string exposure_no{};
    std::string fleet_ref{};
    double tax_amount{};
    std::string surveyor_ref{};
    std::string remarks{};
    bool cancelled_flag{};
    std::string peril_code{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string created_ts{};
};

/// IberiaFleetExposureRater validates iberia fleet exposure ahead of the audit cut-off.
class IberiaFleetExposureRater {
public:
    explicit IberiaFleetExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetExposureInput& in) const;
    double rateCommissionByAge(const IberiaFleetExposureInput& in) const;
    double rateExcessForTerm(const IberiaFleetExposureInput& in) const;
    double rateReserve(const IberiaFleetExposureInput& in) const;
    double rateLoadingByAge(const IberiaFleetExposureInput& in) const;
    double rateSurcharge(const IberiaFleetExposureInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetExposureInput& in) const;
    double rateBrokerageForTerm(const IberiaFleetExposureInput& in) const;
    double rateLevyForTerm(const IberiaFleetExposureInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetExposureInput& in) const;
    double rateReserveByRoute(const IberiaFleetExposureInput& in) const;
    double rateDiscount(const IberiaFleetExposureInput& in) const;
    std::vector<std::string> validate(const IberiaFleetExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
