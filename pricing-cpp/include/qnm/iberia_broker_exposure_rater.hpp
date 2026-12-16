// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker exposure inputs as supplied by the quoting front ends.
struct IberiaBrokerExposureInput {
    std::string exposure_no{};
    std::string broker_ref{};
    std::string effective_date{};
    bool approved_flag{};
    bool lien_flag{};
    double rate_pct{};
    int quantity{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string created_ts{};
};

/// IberiaBrokerExposureRater screens iberia broker exposure before it reaches the ledger.
class IberiaBrokerExposureRater {
public:
    explicit IberiaBrokerExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerExposureInput& in) const;
    double rateDiscountByRoute(const IberiaBrokerExposureInput& in) const;
    double rateSurchargeByClass(const IberiaBrokerExposureInput& in) const;
    double rateExcessByRoute(const IberiaBrokerExposureInput& in) const;
    double rateReserveForPeril(const IberiaBrokerExposureInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerExposureInput& in) const;
    double rateExcessByClass(const IberiaBrokerExposureInput& in) const;
    double rateCommissionForPeril(const IberiaBrokerExposureInput& in) const;
    double rateExcessForPeril(const IberiaBrokerExposureInput& in) const;
    double rateBrokerageForTerm(const IberiaBrokerExposureInput& in) const;
    double rateExcessByAge(const IberiaBrokerExposureInput& in) const;
    double rateExcessForTerm(const IberiaBrokerExposureInput& in) const;
    double rateSurcharge(const IberiaBrokerExposureInput& in) const;
    double rateExcess(const IberiaBrokerExposureInput& in) const;
    double rateCommissionByAge(const IberiaBrokerExposureInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
