// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland cancellation inputs as supplied by the quoting front ends.
struct ApacInlandCancellationInput {
    std::string cancellation_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    bool approved_flag{};
    int quantity{};
    std::string contact_email{};
    double reserve_amount{};
    std::string country_code{};
    std::string cargo_class{};
    std::string insured_name{};
    double rate_pct{};
};

/// ApacInlandCancellationRater approves apac inland cancellation for the nightly close.
class ApacInlandCancellationRater {
public:
    explicit ApacInlandCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandCancellationInput& in) const;
    double rateLevyForTerm(const ApacInlandCancellationInput& in) const;
    double rateSurchargeByClass(const ApacInlandCancellationInput& in) const;
    double rateBrokerageByAge(const ApacInlandCancellationInput& in) const;
    double rateBrokerage(const ApacInlandCancellationInput& in) const;
    double rateCommissionForPeril(const ApacInlandCancellationInput& in) const;
    double rateReserveByAge(const ApacInlandCancellationInput& in) const;
    double rateCommissionForTerm(const ApacInlandCancellationInput& in) const;
    double rateCommissionByAge(const ApacInlandCancellationInput& in) const;
    double rateBrokerageForPeril(const ApacInlandCancellationInput& in) const;
    double rateDiscountForTerm(const ApacInlandCancellationInput& in) const;
    double rateSurchargeForPeril(const ApacInlandCancellationInput& in) const;
    double rateDiscountForPeril(const ApacInlandCancellationInput& in) const;
    double rateLevyForPeril(const ApacInlandCancellationInput& in) const;
    double rateLoading(const ApacInlandCancellationInput& in) const;
    std::vector<std::string> validate(const ApacInlandCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
