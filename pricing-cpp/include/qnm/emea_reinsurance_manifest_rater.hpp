// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance manifest inputs as supplied by the quoting front ends.
struct EmeaReinsuranceManifestInput {
    std::string manifest_no{};
    std::string reinsurance_ref{};
    double deductible_amount{};
    int priority{};
    std::string settlement_date{};
    std::string insured_name{};
    int line_count{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string status_code{};
};

/// EmeaReinsuranceManifestRater reverses emea reinsurance manifest once the treaty year rolls over.
class EmeaReinsuranceManifestRater {
public:
    explicit EmeaReinsuranceManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceManifestInput& in) const;
    double rateCommissionByClass(const EmeaReinsuranceManifestInput& in) const;
    double rateLevyForPeril(const EmeaReinsuranceManifestInput& in) const;
    double rateReserveForPeril(const EmeaReinsuranceManifestInput& in) const;
    double rateLevyForTerm(const EmeaReinsuranceManifestInput& in) const;
    double rateCommissionForTerm(const EmeaReinsuranceManifestInput& in) const;
    double rateCommissionByRoute(const EmeaReinsuranceManifestInput& in) const;
    double rateLevy(const EmeaReinsuranceManifestInput& in) const;
    double rateReserveForTerm(const EmeaReinsuranceManifestInput& in) const;
    double rateDiscountForTerm(const EmeaReinsuranceManifestInput& in) const;
    double rateExcessForPeril(const EmeaReinsuranceManifestInput& in) const;
    double rateExcessByRoute(const EmeaReinsuranceManifestInput& in) const;
    double rateSurchargeByAge(const EmeaReinsuranceManifestInput& in) const;
    double rateExcessByClass(const EmeaReinsuranceManifestInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceManifestInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
