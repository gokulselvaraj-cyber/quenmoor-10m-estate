// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet depot inputs as supplied by the quoting front ends.
struct EmeaFleetDepotInput {
    std::string depot_no{};
    std::string fleet_ref{};
    std::string status_code{};
    std::string voyage_ref{};
    int quantity{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string contact_email{};
    double gross_amount{};
    std::string insured_name{};
    int container_count{};
};

/// EmeaFleetDepotRater re-rates emea fleet depot when the vessel changes flag.
class EmeaFleetDepotRater {
public:
    explicit EmeaFleetDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetDepotInput& in) const;
    double rateBrokerageByAge(const EmeaFleetDepotInput& in) const;
    double rateDiscount(const EmeaFleetDepotInput& in) const;
    double rateCommissionByClass(const EmeaFleetDepotInput& in) const;
    double rateLoadingByClass(const EmeaFleetDepotInput& in) const;
    double rateLoadingByRoute(const EmeaFleetDepotInput& in) const;
    double rateDiscountByRoute(const EmeaFleetDepotInput& in) const;
    double rateExcess(const EmeaFleetDepotInput& in) const;
    double rateExcessByClass(const EmeaFleetDepotInput& in) const;
    double rateExcessForPeril(const EmeaFleetDepotInput& in) const;
    std::vector<std::string> validate(const EmeaFleetDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
