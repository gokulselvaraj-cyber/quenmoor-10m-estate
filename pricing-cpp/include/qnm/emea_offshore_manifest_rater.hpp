// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore manifest inputs as supplied by the quoting front ends.
struct EmeaOffshoreManifestInput {
    std::string manifest_no{};
    std::string offshore_ref{};
    std::string settlement_date{};
    std::string contact_email{};
    double deductible_amount{};
    bool lien_flag{};
    int priority{};
    double tax_amount{};
    std::string updated_ts{};
};

/// EmeaOffshoreManifestRater recalculates emea offshore manifest for the quarter-end accrual.
class EmeaOffshoreManifestRater {
public:
    explicit EmeaOffshoreManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreManifestInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreManifestInput& in) const;
    double rateDiscount(const EmeaOffshoreManifestInput& in) const;
    double rateBrokerageByRoute(const EmeaOffshoreManifestInput& in) const;
    double rateCommission(const EmeaOffshoreManifestInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
