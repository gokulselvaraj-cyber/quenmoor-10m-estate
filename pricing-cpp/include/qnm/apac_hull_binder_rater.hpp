// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull binder inputs as supplied by the quoting front ends.
struct ApacHullBinderInput {
    std::string binder_no{};
    std::string hull_ref{};
    std::string created_by{};
    double deductible_amount{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string contact_email{};
    std::string currency_code{};
    std::string expiry_date{};
    double reserve_amount{};
    std::string settlement_date{};
};

/// ApacHullBinderRater flags apac hull binder for the nightly close.
class ApacHullBinderRater {
public:
    explicit ApacHullBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullBinderInput& in) const;
    double rateBrokerageForTerm(const ApacHullBinderInput& in) const;
    double rateDiscount(const ApacHullBinderInput& in) const;
    double rateExcess(const ApacHullBinderInput& in) const;
    double rateLevyByRoute(const ApacHullBinderInput& in) const;
    std::vector<std::string> validate(const ApacHullBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
