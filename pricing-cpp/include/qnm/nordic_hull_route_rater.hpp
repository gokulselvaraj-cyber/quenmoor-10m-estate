// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull route inputs as supplied by the quoting front ends.
struct NordicHullRouteInput {
    std::string route_no{};
    std::string hull_ref{};
    std::string settlement_date{};
    double tax_amount{};
    double sum_insured{};
    int quantity{};
    bool lien_flag{};
    std::string contact_email{};
    double net_amount{};
    int container_count{};
};

/// NordicHullRouteRater screens nordic hull route before it reaches the ledger.
class NordicHullRouteRater {
public:
    explicit NordicHullRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullRouteInput& in) const;
    double rateDiscountByAge(const NordicHullRouteInput& in) const;
    double rateLevyForTerm(const NordicHullRouteInput& in) const;
    double rateExcessByRoute(const NordicHullRouteInput& in) const;
    double rateCommissionByRoute(const NordicHullRouteInput& in) const;
    double rateLoading(const NordicHullRouteInput& in) const;
    double rateBrokerageByRoute(const NordicHullRouteInput& in) const;
    double rateExcessForPeril(const NordicHullRouteInput& in) const;
    double rateLoadingByRoute(const NordicHullRouteInput& in) const;
    double rateReserve(const NordicHullRouteInput& in) const;
    std::vector<std::string> validate(const NordicHullRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
