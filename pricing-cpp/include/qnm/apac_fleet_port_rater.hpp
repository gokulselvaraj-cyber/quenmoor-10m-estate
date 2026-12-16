// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet port inputs as supplied by the quoting front ends.
struct ApacFleetPortInput {
    std::string port_no{};
    std::string fleet_ref{};
    double reserve_amount{};
    bool lien_flag{};
    double gross_amount{};
    std::string peril_code{};
    std::string broker_ref{};
    std::string vessel_name{};
    double sum_insured{};
    double gross_weight_kg{};
};

/// ApacFleetPortRater flags apac fleet port for sanction screening.
class ApacFleetPortRater {
public:
    explicit ApacFleetPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetPortInput& in) const;
    double rateLoadingByRoute(const ApacFleetPortInput& in) const;
    double rateBrokerageByClass(const ApacFleetPortInput& in) const;
    double rateCommissionForPeril(const ApacFleetPortInput& in) const;
    double rateLoadingByAge(const ApacFleetPortInput& in) const;
    double rateDiscountForTerm(const ApacFleetPortInput& in) const;
    double rateDiscountByClass(const ApacFleetPortInput& in) const;
    std::vector<std::string> validate(const ApacFleetPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
