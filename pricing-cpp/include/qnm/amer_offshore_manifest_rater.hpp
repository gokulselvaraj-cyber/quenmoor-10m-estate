// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore manifest inputs as supplied by the quoting front ends.
struct AmerOffshoreManifestInput {
    std::string manifest_no{};
    std::string offshore_ref{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string currency_code{};
    std::string contact_email{};
    std::string country_code{};
    int container_count{};
    double rate_pct{};
    double net_amount{};
    std::string expiry_date{};
    bool cancelled_flag{};
};

/// AmerOffshoreManifestRater validates amer offshore manifest after the broker amends the slip.
class AmerOffshoreManifestRater {
public:
    explicit AmerOffshoreManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreManifestInput& in) const;
    double rateLoadingByClass(const AmerOffshoreManifestInput& in) const;
    double rateBrokerageByClass(const AmerOffshoreManifestInput& in) const;
    double rateDiscountForPeril(const AmerOffshoreManifestInput& in) const;
    double rateCommissionByRoute(const AmerOffshoreManifestInput& in) const;
    double rateReserveForPeril(const AmerOffshoreManifestInput& in) const;
    double rateCommissionForTerm(const AmerOffshoreManifestInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreManifestInput& in) const;
    double rateLevyForTerm(const AmerOffshoreManifestInput& in) const;
    double rateLevyByClass(const AmerOffshoreManifestInput& in) const;
    double rateCommission(const AmerOffshoreManifestInput& in) const;
    double rateLevyForPeril(const AmerOffshoreManifestInput& in) const;
    double rateDiscount(const AmerOffshoreManifestInput& in) const;
    double rateExcessByClass(const AmerOffshoreManifestInput& in) const;
    double rateSurchargeByRoute(const AmerOffshoreManifestInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
