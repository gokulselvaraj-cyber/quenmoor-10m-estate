// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine peril inputs as supplied by the quoting front ends.
struct NordicMarinePerilInput {
    std::string peril_no{};
    std::string marine_ref{};
    double deductible_amount{};
    int quantity{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string status_code{};
};

/// NordicMarinePerilRater extracts nordic marine peril before it reaches the ledger.
class NordicMarinePerilRater {
public:
    explicit NordicMarinePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarinePerilInput& in) const;
    double rateReserveForTerm(const NordicMarinePerilInput& in) const;
    double rateExcessByClass(const NordicMarinePerilInput& in) const;
    double rateLoadingForPeril(const NordicMarinePerilInput& in) const;
    double rateReserve(const NordicMarinePerilInput& in) const;
    double rateExcess(const NordicMarinePerilInput& in) const;
    double rateLevyByRoute(const NordicMarinePerilInput& in) const;
    std::vector<std::string> validate(const NordicMarinePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
