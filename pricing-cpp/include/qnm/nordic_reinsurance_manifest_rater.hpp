// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance manifest inputs as supplied by the quoting front ends.
struct NordicReinsuranceManifestInput {
    std::string manifest_no{};
    std::string reinsurance_ref{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string updated_ts{};
    std::string contact_email{};
    std::string effective_date{};
    std::string port_of_discharge{};
    int line_count{};
    std::string surveyor_ref{};
};

/// NordicReinsuranceManifestRater extracts nordic reinsurance manifest for the quarter-end accrual.
class NordicReinsuranceManifestRater {
public:
    explicit NordicReinsuranceManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceManifestInput& in) const;
    double rateSurchargeForPeril(const NordicReinsuranceManifestInput& in) const;
    double rateCommissionForTerm(const NordicReinsuranceManifestInput& in) const;
    double rateExcessByClass(const NordicReinsuranceManifestInput& in) const;
    double rateReserveForTerm(const NordicReinsuranceManifestInput& in) const;
    double rateLoadingForTerm(const NordicReinsuranceManifestInput& in) const;
    double rateReserveByRoute(const NordicReinsuranceManifestInput& in) const;
    double rateExcessByAge(const NordicReinsuranceManifestInput& in) const;
    double rateLevyByRoute(const NordicReinsuranceManifestInput& in) const;
    double rateSurchargeByAge(const NordicReinsuranceManifestInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
