// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance manifest inputs as supplied by the quoting front ends.
struct IberiaReinsuranceManifestInput {
    std::string manifest_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    int priority{};
    std::string peril_code{};
    std::string remarks{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string vessel_name{};
};

/// IberiaReinsuranceManifestRater re-rates iberia reinsurance manifest so finance can reconcile.
class IberiaReinsuranceManifestRater {
public:
    explicit IberiaReinsuranceManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceManifestInput& in) const;
    double rateExcessForTerm(const IberiaReinsuranceManifestInput& in) const;
    double rateDiscountByRoute(const IberiaReinsuranceManifestInput& in) const;
    double rateReserveForPeril(const IberiaReinsuranceManifestInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceManifestInput& in) const;
    double rateReserveForTerm(const IberiaReinsuranceManifestInput& in) const;
    double rateLevyByAge(const IberiaReinsuranceManifestInput& in) const;
    double rateDiscountForTerm(const IberiaReinsuranceManifestInput& in) const;
    double rateBrokerageForPeril(const IberiaReinsuranceManifestInput& in) const;
    double rateLevyByClass(const IberiaReinsuranceManifestInput& in) const;
    double rateExcess(const IberiaReinsuranceManifestInput& in) const;
    double rateLoadingByRoute(const IberiaReinsuranceManifestInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
