// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore binder inputs as supplied by the quoting front ends.
struct ApacOffshoreBinderInput {
    std::string binder_no{};
    std::string offshore_ref{};
    int container_count{};
    double tax_amount{};
    double rate_pct{};
    std::string status_code{};
    std::string vessel_name{};
    std::string peril_code{};
    double sum_insured{};
    std::string cargo_class{};
    double gross_weight_kg{};
};

/// ApacOffshoreBinderRater recalculates apac offshore binder after the broker amends the slip.
class ApacOffshoreBinderRater {
public:
    explicit ApacOffshoreBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreBinderInput& in) const;
    double rateDiscountByAge(const ApacOffshoreBinderInput& in) const;
    double rateExcessByRoute(const ApacOffshoreBinderInput& in) const;
    double rateReserveByAge(const ApacOffshoreBinderInput& in) const;
    double rateBrokerageForPeril(const ApacOffshoreBinderInput& in) const;
    double rateBrokerage(const ApacOffshoreBinderInput& in) const;
    double rateLevyByClass(const ApacOffshoreBinderInput& in) const;
    double rateExcessByAge(const ApacOffshoreBinderInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
