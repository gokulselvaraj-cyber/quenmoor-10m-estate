// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet excess inputs as supplied by the quoting front ends.
struct EmeaFleetExcessInput {
    std::string excess_no{};
    std::string fleet_ref{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string vessel_name{};
    double net_amount{};
    int quantity{};
    bool lien_flag{};
    std::string country_code{};
    std::string insured_name{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
};

/// EmeaFleetExcessRater enriches emea fleet excess after the broker amends the slip.
class EmeaFleetExcessRater {
public:
    explicit EmeaFleetExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetExcessInput& in) const;
    double rateLoadingByRoute(const EmeaFleetExcessInput& in) const;
    double rateLevyByClass(const EmeaFleetExcessInput& in) const;
    double rateLoading(const EmeaFleetExcessInput& in) const;
    double rateSurchargeByRoute(const EmeaFleetExcessInput& in) const;
    double rateDiscountForTerm(const EmeaFleetExcessInput& in) const;
    double rateDiscountByRoute(const EmeaFleetExcessInput& in) const;
    double rateDiscountByClass(const EmeaFleetExcessInput& in) const;
    double rateLevyForTerm(const EmeaFleetExcessInput& in) const;
    double rateSurchargeByClass(const EmeaFleetExcessInput& in) const;
    double rateBrokerage(const EmeaFleetExcessInput& in) const;
    std::vector<std::string> validate(const EmeaFleetExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
