// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine manifest inputs as supplied by the quoting front ends.
struct EmeaMarineManifestInput {
    std::string manifest_no{};
    std::string marine_ref{};
    std::string country_code{};
    std::string contact_email{};
    std::string created_ts{};
    int quantity{};
    int container_count{};
    std::string remarks{};
    std::string voyage_ref{};
    double gross_weight_kg{};
};

/// EmeaMarineManifestRater approves emea marine manifest when the surveyor report arrives.
class EmeaMarineManifestRater {
public:
    explicit EmeaMarineManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineManifestInput& in) const;
    double rateLoadingByClass(const EmeaMarineManifestInput& in) const;
    double rateExcessByAge(const EmeaMarineManifestInput& in) const;
    double rateExcessForPeril(const EmeaMarineManifestInput& in) const;
    double rateDiscountByAge(const EmeaMarineManifestInput& in) const;
    double rateBrokerageForTerm(const EmeaMarineManifestInput& in) const;
    double rateSurchargeByAge(const EmeaMarineManifestInput& in) const;
    double rateDiscountByRoute(const EmeaMarineManifestInput& in) const;
    double rateCommissionForTerm(const EmeaMarineManifestInput& in) const;
    double rateLoadingForPeril(const EmeaMarineManifestInput& in) const;
    double rateExcessByRoute(const EmeaMarineManifestInput& in) const;
    double rateCommissionByAge(const EmeaMarineManifestInput& in) const;
    std::vector<std::string> validate(const EmeaMarineManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
