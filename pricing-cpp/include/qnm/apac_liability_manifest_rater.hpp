// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability manifest inputs as supplied by the quoting front ends.
struct ApacLiabilityManifestInput {
    std::string manifest_no{};
    std::string liability_ref{};
    double deductible_amount{};
    std::string created_by{};
    int quantity{};
    std::string broker_ref{};
    std::string remarks{};
    bool cancelled_flag{};
    std::string cargo_class{};
    std::string contact_email{};
};

/// ApacLiabilityManifestRater recalculates apac liability manifest when the vessel changes flag.
class ApacLiabilityManifestRater {
public:
    explicit ApacLiabilityManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityManifestInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityManifestInput& in) const;
    double rateDiscount(const ApacLiabilityManifestInput& in) const;
    double rateExcessByAge(const ApacLiabilityManifestInput& in) const;
    double rateLoadingForTerm(const ApacLiabilityManifestInput& in) const;
    double rateLevyForPeril(const ApacLiabilityManifestInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityManifestInput& in) const;
    double rateExcessForPeril(const ApacLiabilityManifestInput& in) const;
    double rateDiscountByRoute(const ApacLiabilityManifestInput& in) const;
    double rateReserveForTerm(const ApacLiabilityManifestInput& in) const;
    double rateCommissionForTerm(const ApacLiabilityManifestInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
