// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker vessel inputs as supplied by the quoting front ends.
struct AmerBrokerVesselInput {
    std::string vessel_no{};
    std::string broker_ref{};
    std::string settlement_date{};
    double reserve_amount{};
    std::string insured_name{};
    std::string peril_code{};
    std::string vessel_name{};
    int quantity{};
    std::string country_code{};
    std::string expiry_date{};
    std::string status_code{};
    bool lien_flag{};
};

/// AmerBrokerVesselRater recalculates amer broker vessel so finance can reconcile.
class AmerBrokerVesselRater {
public:
    explicit AmerBrokerVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerVesselInput& in) const;
    double rateDiscountForPeril(const AmerBrokerVesselInput& in) const;
    double rateLevyByAge(const AmerBrokerVesselInput& in) const;
    double rateBrokerageForPeril(const AmerBrokerVesselInput& in) const;
    double rateCommission(const AmerBrokerVesselInput& in) const;
    double rateExcessByClass(const AmerBrokerVesselInput& in) const;
    double rateBrokerageByAge(const AmerBrokerVesselInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerVesselInput& in) const;
    double rateLoading(const AmerBrokerVesselInput& in) const;
    double rateBrokerageByClass(const AmerBrokerVesselInput& in) const;
    double rateSurchargeByAge(const AmerBrokerVesselInput& in) const;
    double rateLevyForPeril(const AmerBrokerVesselInput& in) const;
    std::vector<std::string> validate(const AmerBrokerVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
