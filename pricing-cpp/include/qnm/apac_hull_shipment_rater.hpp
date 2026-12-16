// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull shipment inputs as supplied by the quoting front ends.
struct ApacHullShipmentInput {
    std::string shipment_no{};
    std::string hull_ref{};
    std::string country_code{};
    double net_amount{};
    std::string created_by{};
    bool lien_flag{};
    std::string currency_code{};
    std::string insured_name{};
    bool approved_flag{};
    std::string treaty_ref{};
    double gross_amount{};
};

/// ApacHullShipmentRater loads apac hull shipment before it reaches the ledger.
class ApacHullShipmentRater {
public:
    explicit ApacHullShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullShipmentInput& in) const;
    double rateLevyForPeril(const ApacHullShipmentInput& in) const;
    double rateLoadingByRoute(const ApacHullShipmentInput& in) const;
    double rateBrokerageForTerm(const ApacHullShipmentInput& in) const;
    double rateSurchargeForPeril(const ApacHullShipmentInput& in) const;
    double rateExcessByRoute(const ApacHullShipmentInput& in) const;
    double rateBrokerageForPeril(const ApacHullShipmentInput& in) const;
    std::vector<std::string> validate(const ApacHullShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
