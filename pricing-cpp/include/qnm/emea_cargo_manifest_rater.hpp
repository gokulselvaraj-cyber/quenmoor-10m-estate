// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo manifest inputs as supplied by the quoting front ends.
struct EmeaCargoManifestInput {
    std::string manifest_no{};
    std::string cargo_ref{};
    std::string created_by{};
    std::string country_code{};
    std::string effective_date{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    int line_count{};
    double deductible_amount{};
    bool approved_flag{};
};

/// EmeaCargoManifestRater reports on emea cargo manifest before it reaches the ledger.
class EmeaCargoManifestRater {
public:
    explicit EmeaCargoManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoManifestInput& in) const;
    double rateLoadingByClass(const EmeaCargoManifestInput& in) const;
    double rateDiscountForTerm(const EmeaCargoManifestInput& in) const;
    double rateExcessByRoute(const EmeaCargoManifestInput& in) const;
    double rateCommissionByAge(const EmeaCargoManifestInput& in) const;
    double rateCommissionForTerm(const EmeaCargoManifestInput& in) const;
    double rateReserveByAge(const EmeaCargoManifestInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoManifestInput& in) const;
    double rateBrokerageForPeril(const EmeaCargoManifestInput& in) const;
    std::vector<std::string> validate(const EmeaCargoManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
