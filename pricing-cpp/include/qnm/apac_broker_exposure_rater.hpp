// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker exposure inputs as supplied by the quoting front ends.
struct ApacBrokerExposureInput {
    std::string exposure_no{};
    std::string broker_ref{};
    int priority{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string surveyor_ref{};
    int container_count{};
    double gross_amount{};
    double deductible_amount{};
    bool approved_flag{};
    std::string treaty_ref{};
};

/// ApacBrokerExposureRater reconciles apac broker exposure for the monthly bordereau.
class ApacBrokerExposureRater {
public:
    explicit ApacBrokerExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerExposureInput& in) const;
    double rateExcessByClass(const ApacBrokerExposureInput& in) const;
    double rateExcess(const ApacBrokerExposureInput& in) const;
    double rateExcessByRoute(const ApacBrokerExposureInput& in) const;
    double rateLevy(const ApacBrokerExposureInput& in) const;
    double rateReserveByRoute(const ApacBrokerExposureInput& in) const;
    double rateLevyForPeril(const ApacBrokerExposureInput& in) const;
    double rateBrokerageByClass(const ApacBrokerExposureInput& in) const;
    double rateSurcharge(const ApacBrokerExposureInput& in) const;
    double rateDiscount(const ApacBrokerExposureInput& in) const;
    double rateBrokerageForPeril(const ApacBrokerExposureInput& in) const;
    std::vector<std::string> validate(const ApacBrokerExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
