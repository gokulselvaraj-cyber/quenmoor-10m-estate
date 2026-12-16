// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull salvage inputs as supplied by the quoting front ends.
struct NordicHullSalvageInput {
    std::string salvage_no{};
    std::string hull_ref{};
    int container_count{};
    std::string country_code{};
    double deductible_amount{};
    std::string remarks{};
    std::string port_of_loading{};
    bool lien_flag{};
    double reserve_amount{};
    int priority{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string created_ts{};
};

/// NordicHullSalvageRater re-rates nordic hull salvage for the claims handler queue.
class NordicHullSalvageRater {
public:
    explicit NordicHullSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullSalvageInput& in) const;
    double rateReserveForPeril(const NordicHullSalvageInput& in) const;
    double rateBrokerageForTerm(const NordicHullSalvageInput& in) const;
    double rateSurchargeByRoute(const NordicHullSalvageInput& in) const;
    double rateLoadingForTerm(const NordicHullSalvageInput& in) const;
    double rateSurchargeForTerm(const NordicHullSalvageInput& in) const;
    double rateBrokerageForPeril(const NordicHullSalvageInput& in) const;
    double rateLoadingByAge(const NordicHullSalvageInput& in) const;
    double rateLoading(const NordicHullSalvageInput& in) const;
    std::vector<std::string> validate(const NordicHullSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
