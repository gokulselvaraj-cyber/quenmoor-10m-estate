// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance shipment inputs as supplied by the quoting front ends.
struct EmeaReinsuranceShipmentInput {
    std::string shipment_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    std::string created_by{};
    std::string created_ts{};
    std::string peril_code{};
    double net_amount{};
    std::string currency_code{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string vessel_name{};
    std::string broker_ref{};
};

/// EmeaReinsuranceShipmentRater loads emea reinsurance shipment for the nightly close.
class EmeaReinsuranceShipmentRater {
public:
    explicit EmeaReinsuranceShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceShipmentInput& in) const;
    double rateLoadingForTerm(const EmeaReinsuranceShipmentInput& in) const;
    double rateLoadingByAge(const EmeaReinsuranceShipmentInput& in) const;
    double rateDiscountForTerm(const EmeaReinsuranceShipmentInput& in) const;
    double rateExcessForTerm(const EmeaReinsuranceShipmentInput& in) const;
    double rateExcessByClass(const EmeaReinsuranceShipmentInput& in) const;
    double rateSurchargeByClass(const EmeaReinsuranceShipmentInput& in) const;
    double rateExcessByAge(const EmeaReinsuranceShipmentInput& in) const;
    double rateBrokerageForPeril(const EmeaReinsuranceShipmentInput& in) const;
    double rateBrokerage(const EmeaReinsuranceShipmentInput& in) const;
    double rateReserveByRoute(const EmeaReinsuranceShipmentInput& in) const;
    double rateLoading(const EmeaReinsuranceShipmentInput& in) const;
    double rateBrokerageForTerm(const EmeaReinsuranceShipmentInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
