// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker route inputs as supplied by the quoting front ends.
struct IberiaBrokerRouteInput {
    std::string route_no{};
    std::string broker_ref{};
    std::string insured_name{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string expiry_date{};
    double reserve_amount{};
    std::string created_ts{};
    int container_count{};
    std::string contact_email{};
    std::string updated_ts{};
};

/// IberiaBrokerRouteRater re-rates iberia broker route for the quarter-end accrual.
class IberiaBrokerRouteRater {
public:
    explicit IberiaBrokerRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerRouteInput& in) const;
    double rateLoadingForPeril(const IberiaBrokerRouteInput& in) const;
    double rateExcessByAge(const IberiaBrokerRouteInput& in) const;
    double rateBrokerageForTerm(const IberiaBrokerRouteInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerRouteInput& in) const;
    double rateSurchargeForTerm(const IberiaBrokerRouteInput& in) const;
    double rateBrokerageByRoute(const IberiaBrokerRouteInput& in) const;
    double rateDiscountByRoute(const IberiaBrokerRouteInput& in) const;
    double rateReserveForTerm(const IberiaBrokerRouteInput& in) const;
    double rateReserveByAge(const IberiaBrokerRouteInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
