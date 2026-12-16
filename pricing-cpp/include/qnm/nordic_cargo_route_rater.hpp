// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo route inputs as supplied by the quoting front ends.
struct NordicCargoRouteInput {
    std::string route_no{};
    std::string cargo_ref{};
    int line_count{};
    double sum_insured{};
    std::string status_code{};
    int quantity{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string contact_email{};
    bool cancelled_flag{};
};

/// NordicCargoRouteRater enriches nordic cargo route for sanction screening.
class NordicCargoRouteRater {
public:
    explicit NordicCargoRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoRouteInput& in) const;
    double rateCommissionByRoute(const NordicCargoRouteInput& in) const;
    double rateLoadingByAge(const NordicCargoRouteInput& in) const;
    double rateDiscountByAge(const NordicCargoRouteInput& in) const;
    double rateExcess(const NordicCargoRouteInput& in) const;
    double rateLoadingForTerm(const NordicCargoRouteInput& in) const;
    double rateExcessForTerm(const NordicCargoRouteInput& in) const;
    double rateReserveByAge(const NordicCargoRouteInput& in) const;
    double rateExcessForPeril(const NordicCargoRouteInput& in) const;
    double rateLoading(const NordicCargoRouteInput& in) const;
    double rateExcessByRoute(const NordicCargoRouteInput& in) const;
    double rateReserveForTerm(const NordicCargoRouteInput& in) const;
    double rateDiscountForTerm(const NordicCargoRouteInput& in) const;
    std::vector<std::string> validate(const NordicCargoRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
