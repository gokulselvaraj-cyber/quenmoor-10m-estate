// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage renewal inputs as supplied by the quoting front ends.
struct GulfStorageRenewalInput {
    std::string renewal_no{};
    std::string storage_ref{};
    std::string remarks{};
    double rate_pct{};
    std::string expiry_date{};
    double tax_amount{};
    double reserve_amount{};
    std::string currency_code{};
    std::string voyage_ref{};
    double gross_weight_kg{};
};

/// GulfStorageRenewalRater allocates gulf storage renewal when the vessel changes flag.
class GulfStorageRenewalRater {
public:
    explicit GulfStorageRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageRenewalInput& in) const;
    double rateBrokerageForPeril(const GulfStorageRenewalInput& in) const;
    double rateBrokerageByRoute(const GulfStorageRenewalInput& in) const;
    double rateCommissionForTerm(const GulfStorageRenewalInput& in) const;
    double rateSurchargeForPeril(const GulfStorageRenewalInput& in) const;
    double rateLoading(const GulfStorageRenewalInput& in) const;
    double rateLevyForTerm(const GulfStorageRenewalInput& in) const;
    double rateCommissionForPeril(const GulfStorageRenewalInput& in) const;
    std::vector<std::string> validate(const GulfStorageRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
