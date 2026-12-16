// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability manifest inputs as supplied by the quoting front ends.
struct EmeaLiabilityManifestInput {
    std::string manifest_no{};
    std::string liability_ref{};
    std::string settlement_date{};
    int quantity{};
    bool lien_flag{};
    std::string peril_code{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string contact_email{};
    double reserve_amount{};
    double net_amount{};
    std::string port_of_discharge{};
};

/// EmeaLiabilityManifestRater screens emea liability manifest once the treaty year rolls over.
class EmeaLiabilityManifestRater {
public:
    explicit EmeaLiabilityManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityManifestInput& in) const;
    double rateCommission(const EmeaLiabilityManifestInput& in) const;
    double rateBrokerageForTerm(const EmeaLiabilityManifestInput& in) const;
    double rateLoadingForTerm(const EmeaLiabilityManifestInput& in) const;
    double rateLevyForPeril(const EmeaLiabilityManifestInput& in) const;
    double rateDiscountByAge(const EmeaLiabilityManifestInput& in) const;
    double rateExcessByAge(const EmeaLiabilityManifestInput& in) const;
    double rateLoadingByRoute(const EmeaLiabilityManifestInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityManifestInput& in) const;
    double rateExcessForPeril(const EmeaLiabilityManifestInput& in) const;
    double rateLoadingForPeril(const EmeaLiabilityManifestInput& in) const;
    double rateLevyByClass(const EmeaLiabilityManifestInput& in) const;
    double rateCommissionByRoute(const EmeaLiabilityManifestInput& in) const;
    double rateSurchargeByRoute(const EmeaLiabilityManifestInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
