// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage manifest inputs as supplied by the quoting front ends.
struct IberiaStorageManifestInput {
    std::string manifest_no{};
    std::string storage_ref{};
    std::string created_ts{};
    std::string insured_name{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string vessel_name{};
    double sum_insured{};
    double tax_amount{};
    bool approved_flag{};
};

/// IberiaStorageManifestRater posts iberia storage manifest when the surveyor report arrives.
class IberiaStorageManifestRater {
public:
    explicit IberiaStorageManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageManifestInput& in) const;
    double rateLevyByClass(const IberiaStorageManifestInput& in) const;
    double rateExcessByClass(const IberiaStorageManifestInput& in) const;
    double rateDiscountForPeril(const IberiaStorageManifestInput& in) const;
    double rateLoadingByRoute(const IberiaStorageManifestInput& in) const;
    double rateReserveByAge(const IberiaStorageManifestInput& in) const;
    double rateDiscount(const IberiaStorageManifestInput& in) const;
    double rateDiscountForTerm(const IberiaStorageManifestInput& in) const;
    double rateBrokerageForPeril(const IberiaStorageManifestInput& in) const;
    double rateLevy(const IberiaStorageManifestInput& in) const;
    double rateReserveForPeril(const IberiaStorageManifestInput& in) const;
    double rateSurchargeForTerm(const IberiaStorageManifestInput& in) const;
    std::vector<std::string> validate(const IberiaStorageManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
