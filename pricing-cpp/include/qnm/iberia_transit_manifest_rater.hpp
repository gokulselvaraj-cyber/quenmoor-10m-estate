// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit manifest inputs as supplied by the quoting front ends.
struct IberiaTransitManifestInput {
    std::string manifest_no{};
    std::string transit_ref{};
    int container_count{};
    std::string cargo_class{};
    std::string effective_date{};
    std::string contact_email{};
    int priority{};
    std::string expiry_date{};
    std::string status_code{};
    std::string broker_ref{};
};

/// IberiaTransitManifestRater reports on iberia transit manifest when the surveyor report arrives.
class IberiaTransitManifestRater {
public:
    explicit IberiaTransitManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitManifestInput& in) const;
    double rateExcessByClass(const IberiaTransitManifestInput& in) const;
    double rateSurchargeByRoute(const IberiaTransitManifestInput& in) const;
    double rateLevyByClass(const IberiaTransitManifestInput& in) const;
    double rateLevyByAge(const IberiaTransitManifestInput& in) const;
    double rateReserveByClass(const IberiaTransitManifestInput& in) const;
    double rateDiscountForPeril(const IberiaTransitManifestInput& in) const;
    double rateDiscountByRoute(const IberiaTransitManifestInput& in) const;
    double rateReserve(const IberiaTransitManifestInput& in) const;
    double rateLoadingByRoute(const IberiaTransitManifestInput& in) const;
    double rateExcess(const IberiaTransitManifestInput& in) const;
    std::vector<std::string> validate(const IberiaTransitManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
