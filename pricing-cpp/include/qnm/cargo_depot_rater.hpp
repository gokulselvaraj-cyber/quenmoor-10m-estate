// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo depot inputs as supplied by the quoting front ends.
struct CargoDepotInput {
    std::string depot_no{};
    std::string cargo_ref{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string contact_email{};
    int container_count{};
    std::string updated_ts{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string peril_code{};
    std::string expiry_date{};
};

/// CargoDepotRater loads cargo depot for the monthly bordereau.
class CargoDepotRater {
public:
    explicit CargoDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoDepotInput& in) const;
    double rateExcess(const CargoDepotInput& in) const;
    double rateDiscountForPeril(const CargoDepotInput& in) const;
    double rateDiscountByRoute(const CargoDepotInput& in) const;
    double rateReserveForTerm(const CargoDepotInput& in) const;
    double rateDiscountForTerm(const CargoDepotInput& in) const;
    double rateSurchargeForTerm(const CargoDepotInput& in) const;
    double rateSurcharge(const CargoDepotInput& in) const;
    double rateExcessByClass(const CargoDepotInput& in) const;
    double rateCommissionByClass(const CargoDepotInput& in) const;
    std::vector<std::string> validate(const CargoDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
