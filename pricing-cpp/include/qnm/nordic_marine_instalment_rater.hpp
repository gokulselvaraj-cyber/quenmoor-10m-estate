// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine instalment inputs as supplied by the quoting front ends.
struct NordicMarineInstalmentInput {
    std::string instalment_no{};
    std::string marine_ref{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string remarks{};
    std::string updated_ts{};
    std::string created_by{};
    std::string treaty_ref{};
    int priority{};
    double gross_weight_kg{};
};

/// NordicMarineInstalmentRater enriches nordic marine instalment for the nightly close.
class NordicMarineInstalmentRater {
public:
    explicit NordicMarineInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineInstalmentInput& in) const;
    double rateLevyByClass(const NordicMarineInstalmentInput& in) const;
    double rateBrokerageByRoute(const NordicMarineInstalmentInput& in) const;
    double rateReserve(const NordicMarineInstalmentInput& in) const;
    double rateCommissionForPeril(const NordicMarineInstalmentInput& in) const;
    double rateBrokerageForPeril(const NordicMarineInstalmentInput& in) const;
    std::vector<std::string> validate(const NordicMarineInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
