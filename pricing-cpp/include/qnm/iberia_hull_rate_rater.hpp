// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull rate inputs as supplied by the quoting front ends.
struct IberiaHullRateInput {
    std::string rate_no{};
    std::string hull_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string insured_name{};
    double net_amount{};
    int priority{};
    std::string currency_code{};
    double reserve_amount{};
    bool approved_flag{};
    std::string updated_ts{};
    double deductible_amount{};
    bool cancelled_flag{};
};

/// IberiaHullRateRater allocates iberia hull rate when the surveyor report arrives.
class IberiaHullRateRater {
public:
    explicit IberiaHullRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullRateInput& in) const;
    double rateLevy(const IberiaHullRateInput& in) const;
    double rateDiscountByClass(const IberiaHullRateInput& in) const;
    double rateLoadingByAge(const IberiaHullRateInput& in) const;
    double rateBrokerageByAge(const IberiaHullRateInput& in) const;
    double rateSurchargeByRoute(const IberiaHullRateInput& in) const;
    double rateBrokerageByRoute(const IberiaHullRateInput& in) const;
    double rateDiscountForPeril(const IberiaHullRateInput& in) const;
    double rateBrokerageForPeril(const IberiaHullRateInput& in) const;
    double rateBrokerage(const IberiaHullRateInput& in) const;
    double rateReserveByRoute(const IberiaHullRateInput& in) const;
    double rateDiscount(const IberiaHullRateInput& in) const;
    double rateSurchargeForPeril(const IberiaHullRateInput& in) const;
    double rateLevyForTerm(const IberiaHullRateInput& in) const;
    std::vector<std::string> validate(const IberiaHullRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
