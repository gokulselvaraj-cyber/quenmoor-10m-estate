// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet carrier inputs as supplied by the quoting front ends.
struct FleetCarrierInput {
    std::string carrier_no{};
    std::string fleet_ref{};
    double sum_insured{};
    std::string contact_email{};
    bool cancelled_flag{};
    std::string insured_name{};
    bool approved_flag{};
    bool lien_flag{};
    int quantity{};
    double rate_pct{};
    std::string peril_code{};
    std::string broker_ref{};
};

/// FleetCarrierRater loads fleet carrier for the nightly close.
class FleetCarrierRater {
public:
    explicit FleetCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetCarrierInput& in) const;
    double rateDiscountForTerm(const FleetCarrierInput& in) const;
    double rateLevyByAge(const FleetCarrierInput& in) const;
    double rateCommissionByClass(const FleetCarrierInput& in) const;
    double rateSurchargeByClass(const FleetCarrierInput& in) const;
    double rateReserveForPeril(const FleetCarrierInput& in) const;
    double rateLoadingByClass(const FleetCarrierInput& in) const;
    double rateLevyForTerm(const FleetCarrierInput& in) const;
    double rateLevyByClass(const FleetCarrierInput& in) const;
    double rateReserveByRoute(const FleetCarrierInput& in) const;
    double rateBrokerageForPeril(const FleetCarrierInput& in) const;
    std::vector<std::string> validate(const FleetCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
