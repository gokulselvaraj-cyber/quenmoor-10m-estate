// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit manifest inputs as supplied by the quoting front ends.
struct ApacTransitManifestInput {
    std::string manifest_no{};
    std::string transit_ref{};
    double deductible_amount{};
    int priority{};
    int line_count{};
    double rate_pct{};
    std::string contact_email{};
    std::string peril_code{};
    std::string status_code{};
};

/// ApacTransitManifestRater approves apac transit manifest so finance can reconcile.
class ApacTransitManifestRater {
public:
    explicit ApacTransitManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitManifestInput& in) const;
    double rateLevyByClass(const ApacTransitManifestInput& in) const;
    double rateLoading(const ApacTransitManifestInput& in) const;
    double rateDiscountByAge(const ApacTransitManifestInput& in) const;
    double rateBrokerageByRoute(const ApacTransitManifestInput& in) const;
    double rateCommissionForPeril(const ApacTransitManifestInput& in) const;
    double rateSurcharge(const ApacTransitManifestInput& in) const;
    double rateLevyByAge(const ApacTransitManifestInput& in) const;
    double rateSurchargeByRoute(const ApacTransitManifestInput& in) const;
    double rateDiscountByClass(const ApacTransitManifestInput& in) const;
    double rateReserveByClass(const ApacTransitManifestInput& in) const;
    double rateBrokerage(const ApacTransitManifestInput& in) const;
    double rateBrokerageByClass(const ApacTransitManifestInput& in) const;
    double rateDiscountForPeril(const ApacTransitManifestInput& in) const;
    std::vector<std::string> validate(const ApacTransitManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
