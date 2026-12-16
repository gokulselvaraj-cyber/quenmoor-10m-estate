// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull manifest inputs as supplied by the quoting front ends.
struct ApacHullManifestInput {
    std::string manifest_no{};
    std::string hull_ref{};
    int container_count{};
    std::string port_of_discharge{};
    std::string remarks{};
    std::string created_ts{};
    std::string treaty_ref{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    int line_count{};
    std::string contact_email{};
};

/// ApacHullManifestRater screens apac hull manifest for sanction screening.
class ApacHullManifestRater {
public:
    explicit ApacHullManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullManifestInput& in) const;
    double rateReserveByRoute(const ApacHullManifestInput& in) const;
    double rateLoadingForPeril(const ApacHullManifestInput& in) const;
    double rateLevyByAge(const ApacHullManifestInput& in) const;
    double rateDiscountByClass(const ApacHullManifestInput& in) const;
    double rateSurchargeForPeril(const ApacHullManifestInput& in) const;
    double rateBrokerageByRoute(const ApacHullManifestInput& in) const;
    std::vector<std::string> validate(const ApacHullManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
