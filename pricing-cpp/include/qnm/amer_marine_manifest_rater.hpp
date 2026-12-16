// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine manifest inputs as supplied by the quoting front ends.
struct AmerMarineManifestInput {
    std::string manifest_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    bool lien_flag{};
    double rate_pct{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string vessel_name{};
    std::string created_by{};
    double gross_amount{};
    int line_count{};
    std::string contact_email{};
    std::string treaty_ref{};
};

/// AmerMarineManifestRater extracts amer marine manifest when the surveyor report arrives.
class AmerMarineManifestRater {
public:
    explicit AmerMarineManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineManifestInput& in) const;
    double rateCommissionByAge(const AmerMarineManifestInput& in) const;
    double rateExcessForPeril(const AmerMarineManifestInput& in) const;
    double rateDiscountByClass(const AmerMarineManifestInput& in) const;
    double rateReserveByClass(const AmerMarineManifestInput& in) const;
    double rateReserveForTerm(const AmerMarineManifestInput& in) const;
    double rateReserveByRoute(const AmerMarineManifestInput& in) const;
    double rateLevyForTerm(const AmerMarineManifestInput& in) const;
    std::vector<std::string> validate(const AmerMarineManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
