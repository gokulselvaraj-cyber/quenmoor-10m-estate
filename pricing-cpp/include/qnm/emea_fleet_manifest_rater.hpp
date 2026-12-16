// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet manifest inputs as supplied by the quoting front ends.
struct EmeaFleetManifestInput {
    std::string manifest_no{};
    std::string fleet_ref{};
    int priority{};
    std::string insured_name{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string currency_code{};
    int quantity{};
    double deductible_amount{};
    double tax_amount{};
    bool lien_flag{};
};

/// EmeaFleetManifestRater reverses emea fleet manifest so finance can reconcile.
class EmeaFleetManifestRater {
public:
    explicit EmeaFleetManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetManifestInput& in) const;
    double rateLevyByClass(const EmeaFleetManifestInput& in) const;
    double rateBrokerage(const EmeaFleetManifestInput& in) const;
    double rateBrokerageForTerm(const EmeaFleetManifestInput& in) const;
    double rateReserveForTerm(const EmeaFleetManifestInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetManifestInput& in) const;
    double rateExcessForPeril(const EmeaFleetManifestInput& in) const;
    double rateLoadingByAge(const EmeaFleetManifestInput& in) const;
    double rateExcess(const EmeaFleetManifestInput& in) const;
    double rateLoadingByClass(const EmeaFleetManifestInput& in) const;
    double rateBrokerageByRoute(const EmeaFleetManifestInput& in) const;
    double rateExcessForTerm(const EmeaFleetManifestInput& in) const;
    double rateDiscountForPeril(const EmeaFleetManifestInput& in) const;
    std::vector<std::string> validate(const EmeaFleetManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
