// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker manifest inputs as supplied by the quoting front ends.
struct GulfBrokerManifestInput {
    std::string manifest_no{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string cargo_class{};
    int quantity{};
    double gross_amount{};
    std::string created_ts{};
    std::string status_code{};
    bool approved_flag{};
    double rate_pct{};
};

/// GulfBrokerManifestRater extracts gulf broker manifest for the nightly close.
class GulfBrokerManifestRater {
public:
    explicit GulfBrokerManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerManifestInput& in) const;
    double rateCommissionForTerm(const GulfBrokerManifestInput& in) const;
    double rateLevyForPeril(const GulfBrokerManifestInput& in) const;
    double rateSurcharge(const GulfBrokerManifestInput& in) const;
    double rateBrokerageByRoute(const GulfBrokerManifestInput& in) const;
    double rateLoadingForPeril(const GulfBrokerManifestInput& in) const;
    double rateLoading(const GulfBrokerManifestInput& in) const;
    double rateCommissionForPeril(const GulfBrokerManifestInput& in) const;
    double rateBrokerageByClass(const GulfBrokerManifestInput& in) const;
    double rateDiscountForPeril(const GulfBrokerManifestInput& in) const;
    double rateBrokerageByAge(const GulfBrokerManifestInput& in) const;
    std::vector<std::string> validate(const GulfBrokerManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
