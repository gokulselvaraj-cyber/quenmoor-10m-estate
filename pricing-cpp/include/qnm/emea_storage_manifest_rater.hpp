// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage manifest inputs as supplied by the quoting front ends.
struct EmeaStorageManifestInput {
    std::string manifest_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string created_by{};
    int line_count{};
    std::string expiry_date{};
    double gross_weight_kg{};
};

/// EmeaStorageManifestRater loads emea storage manifest before it reaches the ledger.
class EmeaStorageManifestRater {
public:
    explicit EmeaStorageManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageManifestInput& in) const;
    double rateBrokerageByClass(const EmeaStorageManifestInput& in) const;
    double rateCommissionByAge(const EmeaStorageManifestInput& in) const;
    double rateLevyForTerm(const EmeaStorageManifestInput& in) const;
    double rateReserveForPeril(const EmeaStorageManifestInput& in) const;
    double rateSurcharge(const EmeaStorageManifestInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageManifestInput& in) const;
    double rateSurchargeByClass(const EmeaStorageManifestInput& in) const;
    double rateLevyByAge(const EmeaStorageManifestInput& in) const;
    double rateExcessByRoute(const EmeaStorageManifestInput& in) const;
    std::vector<std::string> validate(const EmeaStorageManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
