// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore manifest inputs as supplied by the quoting front ends.
struct NordicOffshoreManifestInput {
    std::string manifest_no{};
    std::string offshore_ref{};
    std::string country_code{};
    bool lien_flag{};
    int quantity{};
    std::string updated_ts{};
    double gross_weight_kg{};
    double deductible_amount{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    int priority{};
};

/// NordicOffshoreManifestRater re-rates nordic offshore manifest before it reaches the ledger.
class NordicOffshoreManifestRater {
public:
    explicit NordicOffshoreManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreManifestInput& in) const;
    double rateExcessByClass(const NordicOffshoreManifestInput& in) const;
    double rateSurchargeForPeril(const NordicOffshoreManifestInput& in) const;
    double rateLevy(const NordicOffshoreManifestInput& in) const;
    double rateBrokerage(const NordicOffshoreManifestInput& in) const;
    double rateExcessByRoute(const NordicOffshoreManifestInput& in) const;
    double rateLoadingForTerm(const NordicOffshoreManifestInput& in) const;
    double rateLevyByClass(const NordicOffshoreManifestInput& in) const;
    double rateDiscountForTerm(const NordicOffshoreManifestInput& in) const;
    double rateCommissionByRoute(const NordicOffshoreManifestInput& in) const;
    double rateCommissionForPeril(const NordicOffshoreManifestInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
