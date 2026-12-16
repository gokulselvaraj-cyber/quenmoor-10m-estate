// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage manifest inputs as supplied by the quoting front ends.
struct AmerStorageManifestInput {
    std::string manifest_no{};
    std::string storage_ref{};
    double sum_insured{};
    std::string created_by{};
    std::string currency_code{};
    std::string effective_date{};
    double net_amount{};
    std::string updated_ts{};
    std::string cargo_class{};
};

/// AmerStorageManifestRater flags amer storage manifest for the monthly bordereau.
class AmerStorageManifestRater {
public:
    explicit AmerStorageManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageManifestInput& in) const;
    double rateLoadingByAge(const AmerStorageManifestInput& in) const;
    double rateExcessByAge(const AmerStorageManifestInput& in) const;
    double rateCommissionForTerm(const AmerStorageManifestInput& in) const;
    double rateExcessForPeril(const AmerStorageManifestInput& in) const;
    double rateBrokerageByRoute(const AmerStorageManifestInput& in) const;
    double rateBrokerageByClass(const AmerStorageManifestInput& in) const;
    double rateSurchargeByAge(const AmerStorageManifestInput& in) const;
    double rateLoading(const AmerStorageManifestInput& in) const;
    double rateSurcharge(const AmerStorageManifestInput& in) const;
    std::vector<std::string> validate(const AmerStorageManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
