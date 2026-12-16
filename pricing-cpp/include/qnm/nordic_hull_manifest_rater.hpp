// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull manifest inputs as supplied by the quoting front ends.
struct NordicHullManifestInput {
    std::string manifest_no{};
    std::string hull_ref{};
    std::string cargo_class{};
    std::string treaty_ref{};
    double reserve_amount{};
    bool lien_flag{};
    std::string updated_ts{};
    int priority{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string country_code{};
    double net_amount{};
};

/// NordicHullManifestRater screens nordic hull manifest for the quarter-end accrual.
class NordicHullManifestRater {
public:
    explicit NordicHullManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullManifestInput& in) const;
    double rateCommissionForTerm(const NordicHullManifestInput& in) const;
    double rateLevy(const NordicHullManifestInput& in) const;
    double rateDiscountByClass(const NordicHullManifestInput& in) const;
    double rateCommissionByRoute(const NordicHullManifestInput& in) const;
    double rateDiscountByAge(const NordicHullManifestInput& in) const;
    double rateSurchargeByAge(const NordicHullManifestInput& in) const;
    double rateCommission(const NordicHullManifestInput& in) const;
    double rateExcessByClass(const NordicHullManifestInput& in) const;
    double rateLoadingByRoute(const NordicHullManifestInput& in) const;
    double rateLevyByClass(const NordicHullManifestInput& in) const;
    std::vector<std::string> validate(const NordicHullManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
