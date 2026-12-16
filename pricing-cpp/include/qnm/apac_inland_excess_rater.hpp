// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland excess inputs as supplied by the quoting front ends.
struct ApacInlandExcessInput {
    std::string excess_no{};
    std::string inland_ref{};
    double gross_weight_kg{};
    std::string remarks{};
    int priority{};
    double rate_pct{};
    double net_amount{};
    std::string insured_name{};
    int line_count{};
    std::string created_by{};
    bool cancelled_flag{};
};

/// ApacInlandExcessRater re-rates apac inland excess when the vessel changes flag.
class ApacInlandExcessRater {
public:
    explicit ApacInlandExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandExcessInput& in) const;
    double rateBrokerageForPeril(const ApacInlandExcessInput& in) const;
    double rateDiscountForTerm(const ApacInlandExcessInput& in) const;
    double rateExcessByAge(const ApacInlandExcessInput& in) const;
    double rateLoadingForTerm(const ApacInlandExcessInput& in) const;
    double rateLoadingByRoute(const ApacInlandExcessInput& in) const;
    double rateSurcharge(const ApacInlandExcessInput& in) const;
    double rateCommissionByClass(const ApacInlandExcessInput& in) const;
    double rateSurchargeByClass(const ApacInlandExcessInput& in) const;
    std::vector<std::string> validate(const ApacInlandExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
