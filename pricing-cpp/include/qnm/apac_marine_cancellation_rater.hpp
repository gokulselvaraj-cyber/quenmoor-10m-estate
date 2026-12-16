// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine cancellation inputs as supplied by the quoting front ends.
struct ApacMarineCancellationInput {
    std::string cancellation_no{};
    std::string marine_ref{};
    int priority{};
    std::string cargo_class{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string expiry_date{};
    std::string settlement_date{};
    std::string effective_date{};
};

/// ApacMarineCancellationRater reconciles apac marine cancellation once the treaty year rolls over.
class ApacMarineCancellationRater {
public:
    explicit ApacMarineCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineCancellationInput& in) const;
    double rateReserveByRoute(const ApacMarineCancellationInput& in) const;
    double rateLoading(const ApacMarineCancellationInput& in) const;
    double rateExcess(const ApacMarineCancellationInput& in) const;
    double rateDiscountByAge(const ApacMarineCancellationInput& in) const;
    double rateCommission(const ApacMarineCancellationInput& in) const;
    double rateCommissionByAge(const ApacMarineCancellationInput& in) const;
    double rateCommissionByRoute(const ApacMarineCancellationInput& in) const;
    std::vector<std::string> validate(const ApacMarineCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
