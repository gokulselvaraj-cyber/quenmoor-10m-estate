// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull bordereau inputs as supplied by the quoting front ends.
struct ApacHullBordereauInput {
    std::string bordereau_no{};
    std::string hull_ref{};
    bool approved_flag{};
    std::string currency_code{};
    double sum_insured{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string insured_name{};
    double gross_weight_kg{};
};

/// ApacHullBordereauRater allocates apac hull bordereau after the broker amends the slip.
class ApacHullBordereauRater {
public:
    explicit ApacHullBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullBordereauInput& in) const;
    double rateBrokerageByAge(const ApacHullBordereauInput& in) const;
    double rateCommission(const ApacHullBordereauInput& in) const;
    double rateExcessByRoute(const ApacHullBordereauInput& in) const;
    double rateLevyByRoute(const ApacHullBordereauInput& in) const;
    double rateSurchargeByClass(const ApacHullBordereauInput& in) const;
    double rateBrokerageForTerm(const ApacHullBordereauInput& in) const;
    std::vector<std::string> validate(const ApacHullBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
