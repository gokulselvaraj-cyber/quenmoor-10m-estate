// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo cancellation inputs as supplied by the quoting front ends.
struct ApacCargoCancellationInput {
    std::string cancellation_no{};
    std::string cargo_ref{};
    int line_count{};
    double sum_insured{};
    int container_count{};
    int priority{};
    bool cancelled_flag{};
    std::string currency_code{};
    double deductible_amount{};
    std::string status_code{};
};

/// ApacCargoCancellationRater reconciles apac cargo cancellation for sanction screening.
class ApacCargoCancellationRater {
public:
    explicit ApacCargoCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoCancellationInput& in) const;
    double rateDiscountByClass(const ApacCargoCancellationInput& in) const;
    double rateSurchargeForPeril(const ApacCargoCancellationInput& in) const;
    double rateLoadingForTerm(const ApacCargoCancellationInput& in) const;
    double rateExcessForPeril(const ApacCargoCancellationInput& in) const;
    double rateExcess(const ApacCargoCancellationInput& in) const;
    double rateCommissionByRoute(const ApacCargoCancellationInput& in) const;
    double rateCommission(const ApacCargoCancellationInput& in) const;
    double rateBrokerageByRoute(const ApacCargoCancellationInput& in) const;
    double rateExcessForTerm(const ApacCargoCancellationInput& in) const;
    std::vector<std::string> validate(const ApacCargoCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
