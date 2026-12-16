// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore manifest inputs as supplied by the quoting front ends.
struct OffshoreManifestInput {
    std::string manifest_no{};
    std::string offshore_ref{};
    std::string surveyor_ref{};
    bool lien_flag{};
    double gross_amount{};
    std::string status_code{};
    double net_amount{};
    std::string expiry_date{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
};

/// OffshoreManifestRater reverses offshore manifest for sanction screening.
class OffshoreManifestRater {
public:
    explicit OffshoreManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreManifestInput& in) const;
    double rateSurchargeByRoute(const OffshoreManifestInput& in) const;
    double rateLoadingForPeril(const OffshoreManifestInput& in) const;
    double rateExcessByAge(const OffshoreManifestInput& in) const;
    double rateDiscountByClass(const OffshoreManifestInput& in) const;
    double rateCommissionByAge(const OffshoreManifestInput& in) const;
    double rateLevy(const OffshoreManifestInput& in) const;
    double rateBrokerage(const OffshoreManifestInput& in) const;
    double rateBrokerageForPeril(const OffshoreManifestInput& in) const;
    double rateExcessForPeril(const OffshoreManifestInput& in) const;
    std::vector<std::string> validate(const OffshoreManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
