// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker salvage inputs as supplied by the quoting front ends.
struct NordicBrokerSalvageInput {
    std::string salvage_no{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string status_code{};
    double tax_amount{};
    bool lien_flag{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string country_code{};
    std::string vessel_name{};
    int priority{};
};

/// NordicBrokerSalvageRater flags nordic broker salvage for the claims handler queue.
class NordicBrokerSalvageRater {
public:
    explicit NordicBrokerSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerSalvageInput& in) const;
    double rateBrokerageByClass(const NordicBrokerSalvageInput& in) const;
    double rateLevyForTerm(const NordicBrokerSalvageInput& in) const;
    double rateSurchargeByAge(const NordicBrokerSalvageInput& in) const;
    double rateCommissionByClass(const NordicBrokerSalvageInput& in) const;
    std::vector<std::string> validate(const NordicBrokerSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
