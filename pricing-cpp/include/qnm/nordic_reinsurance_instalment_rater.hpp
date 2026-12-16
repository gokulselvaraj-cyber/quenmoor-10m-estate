// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance instalment inputs as supplied by the quoting front ends.
struct NordicReinsuranceInstalmentInput {
    std::string instalment_no{};
    std::string reinsurance_ref{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string created_ts{};
    std::string broker_ref{};
    double gross_weight_kg{};
    double net_amount{};
    std::string remarks{};
};

/// NordicReinsuranceInstalmentRater archives nordic reinsurance instalment when the vessel changes flag.
class NordicReinsuranceInstalmentRater {
public:
    explicit NordicReinsuranceInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceInstalmentInput& in) const;
    double rateLevyByRoute(const NordicReinsuranceInstalmentInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceInstalmentInput& in) const;
    double rateLevyByClass(const NordicReinsuranceInstalmentInput& in) const;
    double rateSurchargeByRoute(const NordicReinsuranceInstalmentInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
