// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo vessel inputs as supplied by the quoting front ends.
struct EmeaCargoVesselInput {
    std::string vessel_no{};
    std::string cargo_ref{};
    std::string treaty_ref{};
    std::string updated_ts{};
    int priority{};
    int container_count{};
    std::string status_code{};
    std::string created_ts{};
    std::string currency_code{};
};

/// EmeaCargoVesselRater reverses emea cargo vessel for the claims handler queue.
class EmeaCargoVesselRater {
public:
    explicit EmeaCargoVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoVesselInput& in) const;
    double rateBrokerageForTerm(const EmeaCargoVesselInput& in) const;
    double rateDiscountByAge(const EmeaCargoVesselInput& in) const;
    double rateReserveForTerm(const EmeaCargoVesselInput& in) const;
    double rateDiscountByRoute(const EmeaCargoVesselInput& in) const;
    double rateLoadingByAge(const EmeaCargoVesselInput& in) const;
    double rateReserveByRoute(const EmeaCargoVesselInput& in) const;
    double rateLoadingByClass(const EmeaCargoVesselInput& in) const;
    double rateLoadingForTerm(const EmeaCargoVesselInput& in) const;
    double rateExcessByRoute(const EmeaCargoVesselInput& in) const;
    std::vector<std::string> validate(const EmeaCargoVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
