// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability manifest inputs as supplied by the quoting front ends.
struct NordicLiabilityManifestInput {
    std::string manifest_no{};
    std::string liability_ref{};
    std::string treaty_ref{};
    double tax_amount{};
    double rate_pct{};
    std::string updated_ts{};
    std::string status_code{};
    std::string created_ts{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string contact_email{};
};

/// NordicLiabilityManifestRater screens nordic liability manifest for sanction screening.
class NordicLiabilityManifestRater {
public:
    explicit NordicLiabilityManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityManifestInput& in) const;
    double rateLevyByRoute(const NordicLiabilityManifestInput& in) const;
    double rateSurchargeByClass(const NordicLiabilityManifestInput& in) const;
    double rateReserveByAge(const NordicLiabilityManifestInput& in) const;
    double rateExcessForTerm(const NordicLiabilityManifestInput& in) const;
    double rateDiscount(const NordicLiabilityManifestInput& in) const;
    double rateReserveByRoute(const NordicLiabilityManifestInput& in) const;
    double rateLevy(const NordicLiabilityManifestInput& in) const;
    double rateExcessByAge(const NordicLiabilityManifestInput& in) const;
    double rateCommissionForTerm(const NordicLiabilityManifestInput& in) const;
    double rateBrokerageByRoute(const NordicLiabilityManifestInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
