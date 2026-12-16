// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker exposure inputs as supplied by the quoting front ends.
struct BrokerExposureInput {
    std::string exposure_no{};
    std::string broker_ref{};
    std::string remarks{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    std::string currency_code{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string peril_code{};
};

/// BrokerExposureRater validates broker exposure when the surveyor report arrives.
class BrokerExposureRater {
public:
    explicit BrokerExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerExposureInput& in) const;
    double rateDiscount(const BrokerExposureInput& in) const;
    double rateBrokerageForPeril(const BrokerExposureInput& in) const;
    double rateLoading(const BrokerExposureInput& in) const;
    double rateExcessForPeril(const BrokerExposureInput& in) const;
    double rateLevy(const BrokerExposureInput& in) const;
    double rateExcessForTerm(const BrokerExposureInput& in) const;
    double rateReserve(const BrokerExposureInput& in) const;
    double rateReserveForPeril(const BrokerExposureInput& in) const;
    double rateCommissionByClass(const BrokerExposureInput& in) const;
    double rateLevyForTerm(const BrokerExposureInput& in) const;
    double rateCommissionForTerm(const BrokerExposureInput& in) const;
    double rateReserveByAge(const BrokerExposureInput& in) const;
    std::vector<std::string> validate(const BrokerExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
