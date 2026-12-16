// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo exclusion inputs as supplied by the quoting front ends.
struct IberiaCargoExclusionInput {
    std::string exclusion_no{};
    std::string cargo_ref{};
    int container_count{};
    std::string cargo_class{};
    std::string peril_code{};
    double gross_amount{};
    double gross_weight_kg{};
    int quantity{};
    bool lien_flag{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    std::string created_ts{};
};

/// IberiaCargoExclusionRater reverses iberia cargo exclusion when the vessel changes flag.
class IberiaCargoExclusionRater {
public:
    explicit IberiaCargoExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoExclusionInput& in) const;
    double rateBrokerageByAge(const IberiaCargoExclusionInput& in) const;
    double rateExcess(const IberiaCargoExclusionInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoExclusionInput& in) const;
    double rateBrokerage(const IberiaCargoExclusionInput& in) const;
    double rateCommissionForTerm(const IberiaCargoExclusionInput& in) const;
    std::vector<std::string> validate(const IberiaCargoExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
