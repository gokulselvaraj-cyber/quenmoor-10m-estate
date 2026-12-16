// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability manifest inputs as supplied by the quoting front ends.
struct IberiaLiabilityManifestInput {
    std::string manifest_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string created_by{};
    double reserve_amount{};
    std::string remarks{};
    std::string created_ts{};
};

/// IberiaLiabilityManifestRater reconciles iberia liability manifest once the treaty year rolls over.
class IberiaLiabilityManifestRater {
public:
    explicit IberiaLiabilityManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityManifestInput& in) const;
    double rateDiscountForTerm(const IberiaLiabilityManifestInput& in) const;
    double rateBrokerageByAge(const IberiaLiabilityManifestInput& in) const;
    double rateReserveByRoute(const IberiaLiabilityManifestInput& in) const;
    double rateDiscount(const IberiaLiabilityManifestInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityManifestInput& in) const;
    double rateLoadingByRoute(const IberiaLiabilityManifestInput& in) const;
    double rateCommissionForPeril(const IberiaLiabilityManifestInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
