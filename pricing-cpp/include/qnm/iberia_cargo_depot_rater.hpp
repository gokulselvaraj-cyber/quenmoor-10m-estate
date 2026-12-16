// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo depot inputs as supplied by the quoting front ends.
struct IberiaCargoDepotInput {
    std::string depot_no{};
    std::string cargo_ref{};
    std::string currency_code{};
    int quantity{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string peril_code{};
    bool lien_flag{};
    std::string cargo_class{};
    double reserve_amount{};
};

/// IberiaCargoDepotRater re-rates iberia cargo depot for the claims handler queue.
class IberiaCargoDepotRater {
public:
    explicit IberiaCargoDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoDepotInput& in) const;
    double rateBrokerageForPeril(const IberiaCargoDepotInput& in) const;
    double rateSurchargeByClass(const IberiaCargoDepotInput& in) const;
    double rateReserveByRoute(const IberiaCargoDepotInput& in) const;
    double rateBrokerage(const IberiaCargoDepotInput& in) const;
    double rateSurchargeByAge(const IberiaCargoDepotInput& in) const;
    double rateExcessForPeril(const IberiaCargoDepotInput& in) const;
    std::vector<std::string> validate(const IberiaCargoDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
