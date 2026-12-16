// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull peril inputs as supplied by the quoting front ends.
struct IberiaHullPerilInput {
    std::string peril_no{};
    std::string hull_ref{};
    std::string cargo_class{};
    double net_amount{};
    int container_count{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string currency_code{};
    int line_count{};
    double deductible_amount{};
    double tax_amount{};
    std::string settlement_date{};
};

/// IberiaHullPerilRater enriches iberia hull peril so finance can reconcile.
class IberiaHullPerilRater {
public:
    explicit IberiaHullPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullPerilInput& in) const;
    double rateLevyByRoute(const IberiaHullPerilInput& in) const;
    double rateExcessByRoute(const IberiaHullPerilInput& in) const;
    double rateReserveByRoute(const IberiaHullPerilInput& in) const;
    double rateBrokerageForPeril(const IberiaHullPerilInput& in) const;
    double rateDiscountForTerm(const IberiaHullPerilInput& in) const;
    std::vector<std::string> validate(const IberiaHullPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
