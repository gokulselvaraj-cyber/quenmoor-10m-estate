// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo salvage inputs as supplied by the quoting front ends.
struct NordicCargoSalvageInput {
    std::string salvage_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    bool cancelled_flag{};
    std::string peril_code{};
    std::string insured_name{};
    std::string updated_ts{};
    int container_count{};
    std::string treaty_ref{};
};

/// NordicCargoSalvageRater archives nordic cargo salvage so finance can reconcile.
class NordicCargoSalvageRater {
public:
    explicit NordicCargoSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoSalvageInput& in) const;
    double rateLoadingByClass(const NordicCargoSalvageInput& in) const;
    double rateExcessForTerm(const NordicCargoSalvageInput& in) const;
    double rateReserveByClass(const NordicCargoSalvageInput& in) const;
    double rateLevy(const NordicCargoSalvageInput& in) const;
    double rateReserveForPeril(const NordicCargoSalvageInput& in) const;
    std::vector<std::string> validate(const NordicCargoSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
