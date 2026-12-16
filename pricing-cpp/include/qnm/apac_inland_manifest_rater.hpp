// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland manifest inputs as supplied by the quoting front ends.
struct ApacInlandManifestInput {
    std::string manifest_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    double reserve_amount{};
    int quantity{};
    double gross_weight_kg{};
};

/// ApacInlandManifestRater loads apac inland manifest so finance can reconcile.
class ApacInlandManifestRater {
public:
    explicit ApacInlandManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandManifestInput& in) const;
    double rateDiscountByRoute(const ApacInlandManifestInput& in) const;
    double rateSurchargeForPeril(const ApacInlandManifestInput& in) const;
    double rateReserveByAge(const ApacInlandManifestInput& in) const;
    double rateBrokerageByAge(const ApacInlandManifestInput& in) const;
    double rateDiscount(const ApacInlandManifestInput& in) const;
    double rateSurchargeByRoute(const ApacInlandManifestInput& in) const;
    double rateReserveByClass(const ApacInlandManifestInput& in) const;
    double rateSurchargeByAge(const ApacInlandManifestInput& in) const;
    double rateDiscountForPeril(const ApacInlandManifestInput& in) const;
    double rateLevyForPeril(const ApacInlandManifestInput& in) const;
    double rateDiscountByClass(const ApacInlandManifestInput& in) const;
    double rateLoadingByAge(const ApacInlandManifestInput& in) const;
    double rateExcessForPeril(const ApacInlandManifestInput& in) const;
    double rateLoadingForPeril(const ApacInlandManifestInput& in) const;
    std::vector<std::string> validate(const ApacInlandManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
