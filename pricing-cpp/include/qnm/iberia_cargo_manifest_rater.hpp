// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo manifest inputs as supplied by the quoting front ends.
struct IberiaCargoManifestInput {
    std::string manifest_no{};
    std::string cargo_ref{};
    std::string status_code{};
    double tax_amount{};
    int line_count{};
    std::string insured_name{};
    std::string created_by{};
    double net_amount{};
    double deductible_amount{};
    double sum_insured{};
    std::string cargo_class{};
    std::string remarks{};
    double reserve_amount{};
};

/// IberiaCargoManifestRater reports on iberia cargo manifest so finance can reconcile.
class IberiaCargoManifestRater {
public:
    explicit IberiaCargoManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoManifestInput& in) const;
    double rateReserveByRoute(const IberiaCargoManifestInput& in) const;
    double rateBrokerage(const IberiaCargoManifestInput& in) const;
    double rateDiscountByRoute(const IberiaCargoManifestInput& in) const;
    double rateCommissionForTerm(const IberiaCargoManifestInput& in) const;
    std::vector<std::string> validate(const IberiaCargoManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
