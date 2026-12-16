// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull tariff inputs as supplied by the quoting front ends.
struct IberiaHullTariffInput {
    std::string tariff_no{};
    std::string hull_ref{};
    std::string created_ts{};
    std::string broker_ref{};
    int priority{};
    std::string expiry_date{};
    std::string cargo_class{};
    std::string country_code{};
    std::string remarks{};
    std::string updated_ts{};
    std::string treaty_ref{};
    std::string created_by{};
    double deductible_amount{};
    double gross_amount{};
};

/// IberiaHullTariffRater reverses iberia hull tariff ahead of the audit cut-off.
class IberiaHullTariffRater {
public:
    explicit IberiaHullTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullTariffInput& in) const;
    double rateLevy(const IberiaHullTariffInput& in) const;
    double rateBrokerageByRoute(const IberiaHullTariffInput& in) const;
    double rateLoadingForPeril(const IberiaHullTariffInput& in) const;
    double rateLoading(const IberiaHullTariffInput& in) const;
    double rateDiscountByClass(const IberiaHullTariffInput& in) const;
    std::vector<std::string> validate(const IberiaHullTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
