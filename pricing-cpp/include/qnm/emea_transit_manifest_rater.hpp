// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit manifest inputs as supplied by the quoting front ends.
struct EmeaTransitManifestInput {
    std::string manifest_no{};
    std::string transit_ref{};
    std::string contact_email{};
    std::string status_code{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string peril_code{};
    std::string effective_date{};
    double reserve_amount{};
    std::string remarks{};
};

/// EmeaTransitManifestRater loads emea transit manifest for the claims handler queue.
class EmeaTransitManifestRater {
public:
    explicit EmeaTransitManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitManifestInput& in) const;
    double rateExcessForPeril(const EmeaTransitManifestInput& in) const;
    double rateBrokerageByAge(const EmeaTransitManifestInput& in) const;
    double rateCommissionForTerm(const EmeaTransitManifestInput& in) const;
    double rateBrokerageForTerm(const EmeaTransitManifestInput& in) const;
    double rateLevy(const EmeaTransitManifestInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitManifestInput& in) const;
    double rateLoadingForTerm(const EmeaTransitManifestInput& in) const;
    std::vector<std::string> validate(const EmeaTransitManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
