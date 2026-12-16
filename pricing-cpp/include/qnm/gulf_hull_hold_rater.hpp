// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull hold inputs as supplied by the quoting front ends.
struct GulfHullHoldInput {
    std::string hold_no{};
    std::string hull_ref{};
    std::string port_of_discharge{};
    std::string created_ts{};
    std::string status_code{};
    std::string settlement_date{};
    double sum_insured{};
    int quantity{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string cargo_class{};
};

/// GulfHullHoldRater extracts gulf hull hold so finance can reconcile.
class GulfHullHoldRater {
public:
    explicit GulfHullHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullHoldInput& in) const;
    double rateBrokerageByAge(const GulfHullHoldInput& in) const;
    double rateCommissionByAge(const GulfHullHoldInput& in) const;
    double rateBrokerageForPeril(const GulfHullHoldInput& in) const;
    double rateLoadingByRoute(const GulfHullHoldInput& in) const;
    double rateLoading(const GulfHullHoldInput& in) const;
    double rateLoadingByClass(const GulfHullHoldInput& in) const;
    double rateSurchargeForTerm(const GulfHullHoldInput& in) const;
    double rateSurcharge(const GulfHullHoldInput& in) const;
    double rateDiscountForTerm(const GulfHullHoldInput& in) const;
    double rateExcessByClass(const GulfHullHoldInput& in) const;
    std::vector<std::string> validate(const GulfHullHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
