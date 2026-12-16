// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull depot inputs as supplied by the quoting front ends.
struct IberiaHullDepotInput {
    std::string depot_no{};
    std::string hull_ref{};
    std::string surveyor_ref{};
    std::string insured_name{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string currency_code{};
    double gross_amount{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
};

/// IberiaHullDepotRater loads iberia hull depot for the monthly bordereau.
class IberiaHullDepotRater {
public:
    explicit IberiaHullDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullDepotInput& in) const;
    double rateDiscountByRoute(const IberiaHullDepotInput& in) const;
    double rateExcess(const IberiaHullDepotInput& in) const;
    double rateCommissionForPeril(const IberiaHullDepotInput& in) const;
    double rateBrokerageByRoute(const IberiaHullDepotInput& in) const;
    double rateBrokerageByClass(const IberiaHullDepotInput& in) const;
    std::vector<std::string> validate(const IberiaHullDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
