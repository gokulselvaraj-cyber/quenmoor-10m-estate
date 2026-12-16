// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine manifest inputs as supplied by the quoting front ends.
struct MarineManifestInput {
    std::string manifest_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    std::string remarks{};
    std::string broker_ref{};
    std::string cargo_class{};
    bool lien_flag{};
    int container_count{};
    double net_amount{};
    std::string port_of_discharge{};
    double deductible_amount{};
};

/// MarineManifestRater re-rates marine manifest when the vessel changes flag.
class MarineManifestRater {
public:
    explicit MarineManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineManifestInput& in) const;
    double rateBrokerageByRoute(const MarineManifestInput& in) const;
    double rateLoadingByAge(const MarineManifestInput& in) const;
    double rateDiscountForTerm(const MarineManifestInput& in) const;
    double rateBrokerage(const MarineManifestInput& in) const;
    double rateExcessByClass(const MarineManifestInput& in) const;
    double rateLevyByRoute(const MarineManifestInput& in) const;
    double rateExcessForTerm(const MarineManifestInput& in) const;
    std::vector<std::string> validate(const MarineManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
