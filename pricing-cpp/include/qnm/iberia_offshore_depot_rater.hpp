// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore depot inputs as supplied by the quoting front ends.
struct IberiaOffshoreDepotInput {
    std::string depot_no{};
    std::string offshore_ref{};
    int quantity{};
    double rate_pct{};
    std::string country_code{};
    std::string cargo_class{};
    int priority{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string created_ts{};
};

/// IberiaOffshoreDepotRater enriches iberia offshore depot for sanction screening.
class IberiaOffshoreDepotRater {
public:
    explicit IberiaOffshoreDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreDepotInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshoreDepotInput& in) const;
    double rateCommission(const IberiaOffshoreDepotInput& in) const;
    double rateLoadingForTerm(const IberiaOffshoreDepotInput& in) const;
    double rateLoading(const IberiaOffshoreDepotInput& in) const;
    double rateReserveByAge(const IberiaOffshoreDepotInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
