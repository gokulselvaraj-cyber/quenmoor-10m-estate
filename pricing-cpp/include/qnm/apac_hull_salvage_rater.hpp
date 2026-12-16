// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull salvage inputs as supplied by the quoting front ends.
struct ApacHullSalvageInput {
    std::string salvage_no{};
    std::string hull_ref{};
    std::string cargo_class{};
    std::string country_code{};
    double deductible_amount{};
    double reserve_amount{};
    std::string created_by{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string treaty_ref{};
};

/// ApacHullSalvageRater approves apac hull salvage when the surveyor report arrives.
class ApacHullSalvageRater {
public:
    explicit ApacHullSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullSalvageInput& in) const;
    double rateDiscount(const ApacHullSalvageInput& in) const;
    double rateBrokerageByClass(const ApacHullSalvageInput& in) const;
    double rateLoadingByClass(const ApacHullSalvageInput& in) const;
    double rateSurchargeByRoute(const ApacHullSalvageInput& in) const;
    double rateDiscountForPeril(const ApacHullSalvageInput& in) const;
    std::vector<std::string> validate(const ApacHullSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
