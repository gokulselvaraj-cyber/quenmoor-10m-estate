// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance manifest inputs as supplied by the quoting front ends.
struct ReinsuranceManifestInput {
    std::string manifest_no{};
    std::string reinsurance_ref{};
    std::string contact_email{};
    int priority{};
    double sum_insured{};
    std::string settlement_date{};
    double gross_amount{};
    std::string vessel_name{};
    bool cancelled_flag{};
};

/// ReinsuranceManifestRater posts reinsurance manifest when the surveyor report arrives.
class ReinsuranceManifestRater {
public:
    explicit ReinsuranceManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceManifestInput& in) const;
    double rateCommissionByAge(const ReinsuranceManifestInput& in) const;
    double rateCommissionByRoute(const ReinsuranceManifestInput& in) const;
    double rateLoading(const ReinsuranceManifestInput& in) const;
    double rateLevyByClass(const ReinsuranceManifestInput& in) const;
    double rateExcess(const ReinsuranceManifestInput& in) const;
    double rateDiscountByRoute(const ReinsuranceManifestInput& in) const;
    double rateExcessByAge(const ReinsuranceManifestInput& in) const;
    double rateBrokerageForTerm(const ReinsuranceManifestInput& in) const;
    double rateCommissionByClass(const ReinsuranceManifestInput& in) const;
    double rateBrokerageByClass(const ReinsuranceManifestInput& in) const;
    double rateLoadingByAge(const ReinsuranceManifestInput& in) const;
    double rateLevyByRoute(const ReinsuranceManifestInput& in) const;
    std::vector<std::string> validate(const ReinsuranceManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
