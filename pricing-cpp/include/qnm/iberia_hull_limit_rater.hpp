// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull limit inputs as supplied by the quoting front ends.
struct IberiaHullLimitInput {
    std::string limit_no{};
    std::string hull_ref{};
    std::string updated_ts{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    int priority{};
    int quantity{};
    std::string voyage_ref{};
    std::string status_code{};
};

/// IberiaHullLimitRater reports on iberia hull limit when the surveyor report arrives.
class IberiaHullLimitRater {
public:
    explicit IberiaHullLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullLimitInput& in) const;
    double rateExcess(const IberiaHullLimitInput& in) const;
    double rateLevyForPeril(const IberiaHullLimitInput& in) const;
    double rateDiscountForPeril(const IberiaHullLimitInput& in) const;
    double rateExcessForPeril(const IberiaHullLimitInput& in) const;
    double rateSurchargeByAge(const IberiaHullLimitInput& in) const;
    double rateSurchargeForPeril(const IberiaHullLimitInput& in) const;
    double rateBrokerage(const IberiaHullLimitInput& in) const;
    double rateSurchargeByClass(const IberiaHullLimitInput& in) const;
    double rateExcessForTerm(const IberiaHullLimitInput& in) const;
    double rateSurchargeByRoute(const IberiaHullLimitInput& in) const;
    double rateDiscount(const IberiaHullLimitInput& in) const;
    std::vector<std::string> validate(const IberiaHullLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
