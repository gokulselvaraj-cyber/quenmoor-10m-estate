// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet salvage inputs as supplied by the quoting front ends.
struct EmeaFleetSalvageInput {
    std::string salvage_no{};
    std::string fleet_ref{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string voyage_ref{};
    int quantity{};
    int line_count{};
    int container_count{};
    std::string contact_email{};
    double deductible_amount{};
    std::string vessel_name{};
    int priority{};
    std::string expiry_date{};
    std::string created_ts{};
};

/// EmeaFleetSalvageRater approves emea fleet salvage for the claims handler queue.
class EmeaFleetSalvageRater {
public:
    explicit EmeaFleetSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetSalvageInput& in) const;
    double rateBrokerageByRoute(const EmeaFleetSalvageInput& in) const;
    double rateSurchargeByRoute(const EmeaFleetSalvageInput& in) const;
    double rateLevyForTerm(const EmeaFleetSalvageInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetSalvageInput& in) const;
    double rateCommissionByAge(const EmeaFleetSalvageInput& in) const;
    std::vector<std::string> validate(const EmeaFleetSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
