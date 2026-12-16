// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo salvage inputs as supplied by the quoting front ends.
struct EmeaCargoSalvageInput {
    std::string salvage_no{};
    std::string cargo_ref{};
    std::string vessel_name{};
    std::string status_code{};
    int line_count{};
    std::string port_of_loading{};
    std::string broker_ref{};
    double rate_pct{};
    double deductible_amount{};
    std::string updated_ts{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string cargo_class{};
};

/// EmeaCargoSalvageRater re-rates emea cargo salvage ahead of the audit cut-off.
class EmeaCargoSalvageRater {
public:
    explicit EmeaCargoSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoSalvageInput& in) const;
    double rateExcessByRoute(const EmeaCargoSalvageInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoSalvageInput& in) const;
    double rateLevyByAge(const EmeaCargoSalvageInput& in) const;
    double rateCommissionByAge(const EmeaCargoSalvageInput& in) const;
    std::vector<std::string> validate(const EmeaCargoSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
