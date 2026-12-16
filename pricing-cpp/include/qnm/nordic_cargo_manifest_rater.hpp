// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo manifest inputs as supplied by the quoting front ends.
struct NordicCargoManifestInput {
    std::string manifest_no{};
    std::string cargo_ref{};
    std::string currency_code{};
    std::string broker_ref{};
    double gross_amount{};
    int quantity{};
    bool cancelled_flag{};
    std::string created_by{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string insured_name{};
    bool lien_flag{};
    std::string expiry_date{};
    double tax_amount{};
};

/// NordicCargoManifestRater re-rates nordic cargo manifest before it reaches the ledger.
class NordicCargoManifestRater {
public:
    explicit NordicCargoManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoManifestInput& in) const;
    double rateReserve(const NordicCargoManifestInput& in) const;
    double rateLevyForTerm(const NordicCargoManifestInput& in) const;
    double rateDiscountForPeril(const NordicCargoManifestInput& in) const;
    double rateBrokerageByClass(const NordicCargoManifestInput& in) const;
    double rateCommissionByRoute(const NordicCargoManifestInput& in) const;
    double rateBrokerageByAge(const NordicCargoManifestInput& in) const;
    double rateExcessForTerm(const NordicCargoManifestInput& in) const;
    double rateSurchargeByAge(const NordicCargoManifestInput& in) const;
    double rateCommissionByClass(const NordicCargoManifestInput& in) const;
    std::vector<std::string> validate(const NordicCargoManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
