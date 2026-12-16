// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland manifest inputs as supplied by the quoting front ends.
struct EmeaInlandManifestInput {
    std::string manifest_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string created_ts{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string remarks{};
    bool lien_flag{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string cargo_class{};
};

/// EmeaInlandManifestRater extracts emea inland manifest for sanction screening.
class EmeaInlandManifestRater {
public:
    explicit EmeaInlandManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandManifestInput& in) const;
    double rateDiscountForTerm(const EmeaInlandManifestInput& in) const;
    double rateExcessByRoute(const EmeaInlandManifestInput& in) const;
    double rateExcessByClass(const EmeaInlandManifestInput& in) const;
    double rateReserveForPeril(const EmeaInlandManifestInput& in) const;
    std::vector<std::string> validate(const EmeaInlandManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
