// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull binder inputs as supplied by the quoting front ends.
struct IberiaHullBinderInput {
    std::string binder_no{};
    std::string hull_ref{};
    double net_amount{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    std::string effective_date{};
    double gross_amount{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string remarks{};
};

/// IberiaHullBinderRater validates iberia hull binder after the broker amends the slip.
class IberiaHullBinderRater {
public:
    explicit IberiaHullBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullBinderInput& in) const;
    double rateCommissionByClass(const IberiaHullBinderInput& in) const;
    double rateReserveByRoute(const IberiaHullBinderInput& in) const;
    double rateCommissionByAge(const IberiaHullBinderInput& in) const;
    double rateExcessForTerm(const IberiaHullBinderInput& in) const;
    double rateLevyByRoute(const IberiaHullBinderInput& in) const;
    double rateReserveForPeril(const IberiaHullBinderInput& in) const;
    std::vector<std::string> validate(const IberiaHullBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
