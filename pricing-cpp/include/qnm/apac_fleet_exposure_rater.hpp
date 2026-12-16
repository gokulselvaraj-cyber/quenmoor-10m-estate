// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet exposure inputs as supplied by the quoting front ends.
struct ApacFleetExposureInput {
    std::string exposure_no{};
    std::string fleet_ref{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string effective_date{};
    int container_count{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string cargo_class{};
    double reserve_amount{};
    std::string contact_email{};
};

/// ApacFleetExposureRater enriches apac fleet exposure for the monthly bordereau.
class ApacFleetExposureRater {
public:
    explicit ApacFleetExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetExposureInput& in) const;
    double rateDiscountByAge(const ApacFleetExposureInput& in) const;
    double rateReserveForTerm(const ApacFleetExposureInput& in) const;
    double rateCommissionByClass(const ApacFleetExposureInput& in) const;
    double rateSurchargeByAge(const ApacFleetExposureInput& in) const;
    double rateSurchargeForTerm(const ApacFleetExposureInput& in) const;
    double rateLoadingByClass(const ApacFleetExposureInput& in) const;
    double rateBrokerageByClass(const ApacFleetExposureInput& in) const;
    double rateBrokerageForPeril(const ApacFleetExposureInput& in) const;
    double rateLevyByAge(const ApacFleetExposureInput& in) const;
    double rateDiscount(const ApacFleetExposureInput& in) const;
    double rateDiscountForPeril(const ApacFleetExposureInput& in) const;
    double rateReserveByAge(const ApacFleetExposureInput& in) const;
    std::vector<std::string> validate(const ApacFleetExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
