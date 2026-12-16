// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance manifest inputs as supplied by the quoting front ends.
struct ApacReinsuranceManifestInput {
    std::string manifest_no{};
    std::string reinsurance_ref{};
    double tax_amount{};
    int container_count{};
    bool lien_flag{};
    std::string insured_name{};
    int priority{};
    std::string contact_email{};
    std::string surveyor_ref{};
    double gross_amount{};
};

/// ApacReinsuranceManifestRater enriches apac reinsurance manifest so finance can reconcile.
class ApacReinsuranceManifestRater {
public:
    explicit ApacReinsuranceManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceManifestInput& in) const;
    double rateCommissionByRoute(const ApacReinsuranceManifestInput& in) const;
    double rateLevyForTerm(const ApacReinsuranceManifestInput& in) const;
    double rateSurchargeByAge(const ApacReinsuranceManifestInput& in) const;
    double rateReserve(const ApacReinsuranceManifestInput& in) const;
    double rateLoadingByRoute(const ApacReinsuranceManifestInput& in) const;
    double rateExcess(const ApacReinsuranceManifestInput& in) const;
    double rateLoadingForTerm(const ApacReinsuranceManifestInput& in) const;
    double rateLoadingForPeril(const ApacReinsuranceManifestInput& in) const;
    double rateReserveByAge(const ApacReinsuranceManifestInput& in) const;
    double rateLoadingByClass(const ApacReinsuranceManifestInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
