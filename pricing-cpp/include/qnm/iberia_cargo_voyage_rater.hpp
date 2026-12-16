// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo voyage inputs as supplied by the quoting front ends.
struct IberiaCargoVoyageInput {
    std::string voyage_no{};
    std::string cargo_ref{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string contact_email{};
    std::string expiry_date{};
    int priority{};
    double gross_weight_kg{};
    double reserve_amount{};
};

/// IberiaCargoVoyageRater archives iberia cargo voyage so finance can reconcile.
class IberiaCargoVoyageRater {
public:
    explicit IberiaCargoVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoVoyageInput& in) const;
    double rateDiscountForTerm(const IberiaCargoVoyageInput& in) const;
    double rateLevyForPeril(const IberiaCargoVoyageInput& in) const;
    double rateSurchargeForPeril(const IberiaCargoVoyageInput& in) const;
    double rateDiscountByAge(const IberiaCargoVoyageInput& in) const;
    std::vector<std::string> validate(const IberiaCargoVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
