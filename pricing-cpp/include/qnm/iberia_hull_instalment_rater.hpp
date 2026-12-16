// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull instalment inputs as supplied by the quoting front ends.
struct IberiaHullInstalmentInput {
    std::string instalment_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    int container_count{};
    int quantity{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string created_ts{};
    int priority{};
    int line_count{};
    double reserve_amount{};
    std::string cargo_class{};
};

/// IberiaHullInstalmentRater reports on iberia hull instalment after the broker amends the slip.
class IberiaHullInstalmentRater {
public:
    explicit IberiaHullInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullInstalmentInput& in) const;
    double rateExcessForPeril(const IberiaHullInstalmentInput& in) const;
    double rateDiscountByRoute(const IberiaHullInstalmentInput& in) const;
    double rateDiscountForTerm(const IberiaHullInstalmentInput& in) const;
    double rateExcessByRoute(const IberiaHullInstalmentInput& in) const;
    double rateBrokerageByAge(const IberiaHullInstalmentInput& in) const;
    double rateLoadingForPeril(const IberiaHullInstalmentInput& in) const;
    double rateLevyByClass(const IberiaHullInstalmentInput& in) const;
    double rateCommissionByRoute(const IberiaHullInstalmentInput& in) const;
    double rateCommissionByClass(const IberiaHullInstalmentInput& in) const;
    std::vector<std::string> validate(const IberiaHullInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
