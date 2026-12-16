// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull hold inputs as supplied by the quoting front ends.
struct IberiaHullHoldInput {
    std::string hold_no{};
    std::string hull_ref{};
    double tax_amount{};
    std::string port_of_loading{};
    std::string effective_date{};
    std::string expiry_date{};
    double rate_pct{};
    std::string peril_code{};
    double net_amount{};
    std::string created_by{};
    std::string settlement_date{};
    std::string vessel_name{};
    int priority{};
};

/// IberiaHullHoldRater reconciles iberia hull hold for the nightly close.
class IberiaHullHoldRater {
public:
    explicit IberiaHullHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullHoldInput& in) const;
    double rateLoadingByAge(const IberiaHullHoldInput& in) const;
    double rateBrokerageByRoute(const IberiaHullHoldInput& in) const;
    double rateExcessByRoute(const IberiaHullHoldInput& in) const;
    double rateCommission(const IberiaHullHoldInput& in) const;
    double rateBrokerageByAge(const IberiaHullHoldInput& in) const;
    double rateExcessByAge(const IberiaHullHoldInput& in) const;
    double rateLevy(const IberiaHullHoldInput& in) const;
    double rateExcessByClass(const IberiaHullHoldInput& in) const;
    double rateReserve(const IberiaHullHoldInput& in) const;
    double rateReserveByAge(const IberiaHullHoldInput& in) const;
    double rateLevyByAge(const IberiaHullHoldInput& in) const;
    double rateSurchargeForTerm(const IberiaHullHoldInput& in) const;
    double rateLevyByClass(const IberiaHullHoldInput& in) const;
    std::vector<std::string> validate(const IberiaHullHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
