// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit manifest inputs as supplied by the quoting front ends.
struct AmerTransitManifestInput {
    std::string manifest_no{};
    std::string transit_ref{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string insured_name{};
    double rate_pct{};
    double tax_amount{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string updated_ts{};
    int container_count{};
};

/// AmerTransitManifestRater reports on amer transit manifest for the monthly bordereau.
class AmerTransitManifestRater {
public:
    explicit AmerTransitManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitManifestInput& in) const;
    double rateExcessForPeril(const AmerTransitManifestInput& in) const;
    double rateSurchargeForTerm(const AmerTransitManifestInput& in) const;
    double rateDiscountByClass(const AmerTransitManifestInput& in) const;
    double rateLoading(const AmerTransitManifestInput& in) const;
    double rateBrokerageByRoute(const AmerTransitManifestInput& in) const;
    double rateSurchargeByRoute(const AmerTransitManifestInput& in) const;
    double rateCommissionForTerm(const AmerTransitManifestInput& in) const;
    double rateExcessByRoute(const AmerTransitManifestInput& in) const;
    double rateBrokerage(const AmerTransitManifestInput& in) const;
    double rateSurchargeByAge(const AmerTransitManifestInput& in) const;
    std::vector<std::string> validate(const AmerTransitManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
