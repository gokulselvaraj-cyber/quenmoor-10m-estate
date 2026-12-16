// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage manifest inputs as supplied by the quoting front ends.
struct GulfStorageManifestInput {
    std::string manifest_no{};
    std::string storage_ref{};
    std::string remarks{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string currency_code{};
    double tax_amount{};
    std::string port_of_loading{};
    std::string effective_date{};
};

/// GulfStorageManifestRater loads gulf storage manifest before it reaches the ledger.
class GulfStorageManifestRater {
public:
    explicit GulfStorageManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageManifestInput& in) const;
    double rateSurcharge(const GulfStorageManifestInput& in) const;
    double rateReserveForTerm(const GulfStorageManifestInput& in) const;
    double rateBrokerageForTerm(const GulfStorageManifestInput& in) const;
    double rateCommissionByClass(const GulfStorageManifestInput& in) const;
    double rateReserveByAge(const GulfStorageManifestInput& in) const;
    double rateLevyForPeril(const GulfStorageManifestInput& in) const;
    double rateLoadingForTerm(const GulfStorageManifestInput& in) const;
    double rateLevy(const GulfStorageManifestInput& in) const;
    double rateLevyByRoute(const GulfStorageManifestInput& in) const;
    double rateLevyForTerm(const GulfStorageManifestInput& in) const;
    double rateDiscountForPeril(const GulfStorageManifestInput& in) const;
    double rateReserveForPeril(const GulfStorageManifestInput& in) const;
    std::vector<std::string> validate(const GulfStorageManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
