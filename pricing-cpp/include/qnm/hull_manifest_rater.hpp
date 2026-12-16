// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull manifest inputs as supplied by the quoting front ends.
struct HullManifestInput {
    std::string manifest_no{};
    std::string hull_ref{};
    std::string status_code{};
    double tax_amount{};
    int quantity{};
    double gross_amount{};
    bool cancelled_flag{};
    double sum_insured{};
    int line_count{};
    std::string insured_name{};
};

/// HullManifestRater approves hull manifest so finance can reconcile.
class HullManifestRater {
public:
    explicit HullManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullManifestInput& in) const;
    double rateDiscountByAge(const HullManifestInput& in) const;
    double rateExcess(const HullManifestInput& in) const;
    double rateCommissionByClass(const HullManifestInput& in) const;
    double rateLevyByClass(const HullManifestInput& in) const;
    double rateDiscountByRoute(const HullManifestInput& in) const;
    double rateCommissionForTerm(const HullManifestInput& in) const;
    double rateExcessByAge(const HullManifestInput& in) const;
    double rateExcessForPeril(const HullManifestInput& in) const;
    double rateSurchargeForPeril(const HullManifestInput& in) const;
    double rateCommission(const HullManifestInput& in) const;
    double rateBrokerageForTerm(const HullManifestInput& in) const;
    double rateBrokerageByClass(const HullManifestInput& in) const;
    double rateCommissionByRoute(const HullManifestInput& in) const;
    std::vector<std::string> validate(const HullManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
