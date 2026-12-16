// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage manifest inputs as supplied by the quoting front ends.
struct NordicStorageManifestInput {
    std::string manifest_no{};
    std::string storage_ref{};
    std::string country_code{};
    std::string created_by{};
    double sum_insured{};
    bool lien_flag{};
    double gross_amount{};
    std::string port_of_loading{};
    std::string cargo_class{};
    double net_amount{};
};

/// NordicStorageManifestRater re-rates nordic storage manifest when the surveyor report arrives.
class NordicStorageManifestRater {
public:
    explicit NordicStorageManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageManifestInput& in) const;
    double rateBrokerageForPeril(const NordicStorageManifestInput& in) const;
    double rateReserveForPeril(const NordicStorageManifestInput& in) const;
    double rateExcessForTerm(const NordicStorageManifestInput& in) const;
    double rateLevyForPeril(const NordicStorageManifestInput& in) const;
    double rateCommissionForPeril(const NordicStorageManifestInput& in) const;
    double rateCommissionByRoute(const NordicStorageManifestInput& in) const;
    double rateReserveForTerm(const NordicStorageManifestInput& in) const;
    std::vector<std::string> validate(const NordicStorageManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
