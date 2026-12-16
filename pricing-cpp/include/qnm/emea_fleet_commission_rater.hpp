// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet commission inputs as supplied by the quoting front ends.
struct EmeaFleetCommissionInput {
    std::string commission_no{};
    std::string fleet_ref{};
    double gross_amount{};
    int priority{};
    std::string vessel_name{};
    std::string updated_ts{};
    int line_count{};
    bool approved_flag{};
    double gross_weight_kg{};
};

/// EmeaFleetCommissionRater allocates emea fleet commission when the vessel changes flag.
class EmeaFleetCommissionRater {
public:
    explicit EmeaFleetCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetCommissionInput& in) const;
    double rateLoadingForPeril(const EmeaFleetCommissionInput& in) const;
    double rateReserveForPeril(const EmeaFleetCommissionInput& in) const;
    double rateLevyForTerm(const EmeaFleetCommissionInput& in) const;
    double rateCommissionByRoute(const EmeaFleetCommissionInput& in) const;
    double rateLevy(const EmeaFleetCommissionInput& in) const;
    std::vector<std::string> validate(const EmeaFleetCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
