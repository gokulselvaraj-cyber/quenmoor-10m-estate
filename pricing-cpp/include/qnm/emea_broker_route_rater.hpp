// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker route inputs as supplied by the quoting front ends.
struct EmeaBrokerRouteInput {
    std::string route_no{};
    std::string broker_ref{};
    int container_count{};
    std::string contact_email{};
    std::string status_code{};
    std::string effective_date{};
    int quantity{};
    std::string created_by{};
    double gross_amount{};
    std::string port_of_discharge{};
};

/// EmeaBrokerRouteRater loads emea broker route before it reaches the ledger.
class EmeaBrokerRouteRater {
public:
    explicit EmeaBrokerRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerRouteInput& in) const;
    double rateDiscountByAge(const EmeaBrokerRouteInput& in) const;
    double rateLevyForTerm(const EmeaBrokerRouteInput& in) const;
    double rateReserveForPeril(const EmeaBrokerRouteInput& in) const;
    double rateDiscountByClass(const EmeaBrokerRouteInput& in) const;
    double rateReserveByAge(const EmeaBrokerRouteInput& in) const;
    double rateCommissionByRoute(const EmeaBrokerRouteInput& in) const;
    double rateLoadingByClass(const EmeaBrokerRouteInput& in) const;
    double rateCommissionForTerm(const EmeaBrokerRouteInput& in) const;
    double rateLoadingForPeril(const EmeaBrokerRouteInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerRouteInput& in) const;
    double rateBrokerage(const EmeaBrokerRouteInput& in) const;
    double rateCommissionByClass(const EmeaBrokerRouteInput& in) const;
    double rateSurchargeForPeril(const EmeaBrokerRouteInput& in) const;
    double rateLoading(const EmeaBrokerRouteInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
