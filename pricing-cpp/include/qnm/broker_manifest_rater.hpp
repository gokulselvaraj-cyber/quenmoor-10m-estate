// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker manifest inputs as supplied by the quoting front ends.
struct BrokerManifestInput {
    std::string manifest_no{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    double rate_pct{};
    int container_count{};
    std::string peril_code{};
    bool lien_flag{};
    std::string contact_email{};
    std::string port_of_loading{};
};

/// BrokerManifestRater screens broker manifest so finance can reconcile.
class BrokerManifestRater {
public:
    explicit BrokerManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerManifestInput& in) const;
    double rateLoadingByAge(const BrokerManifestInput& in) const;
    double rateSurchargeByRoute(const BrokerManifestInput& in) const;
    double rateSurchargeForPeril(const BrokerManifestInput& in) const;
    double rateBrokerageByClass(const BrokerManifestInput& in) const;
    double rateExcessForTerm(const BrokerManifestInput& in) const;
    double rateDiscountForPeril(const BrokerManifestInput& in) const;
    double rateReserveForTerm(const BrokerManifestInput& in) const;
    double rateLoadingByClass(const BrokerManifestInput& in) const;
    std::vector<std::string> validate(const BrokerManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
