// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull binder inputs as supplied by the quoting front ends.
struct AmerHullBinderInput {
    std::string binder_no{};
    std::string hull_ref{};
    int line_count{};
    std::string peril_code{};
    std::string currency_code{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string status_code{};
};

/// AmerHullBinderRater recalculates amer hull binder before it reaches the ledger.
class AmerHullBinderRater {
public:
    explicit AmerHullBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullBinderInput& in) const;
    double rateLevyByRoute(const AmerHullBinderInput& in) const;
    double rateLevyByAge(const AmerHullBinderInput& in) const;
    double rateLevyForPeril(const AmerHullBinderInput& in) const;
    double rateBrokerageByClass(const AmerHullBinderInput& in) const;
    double rateCommissionByRoute(const AmerHullBinderInput& in) const;
    double rateSurchargeByAge(const AmerHullBinderInput& in) const;
    std::vector<std::string> validate(const AmerHullBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
