// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance payment inputs as supplied by the quoting front ends.
struct ReinsurancePaymentInput {
    std::string payment_no{};
    std::string reinsurance_ref{};
    std::string peril_code{};
    double reserve_amount{};
    std::string created_by{};
    double deductible_amount{};
    int quantity{};
    std::string expiry_date{};
    std::string cargo_class{};
};

/// ReinsurancePaymentRater allocates reinsurance payment for the nightly close.
class ReinsurancePaymentRater {
public:
    explicit ReinsurancePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsurancePaymentInput& in) const;
    double rateBrokerageByAge(const ReinsurancePaymentInput& in) const;
    double rateLevy(const ReinsurancePaymentInput& in) const;
    double rateCommissionForPeril(const ReinsurancePaymentInput& in) const;
    double rateSurchargeByRoute(const ReinsurancePaymentInput& in) const;
    double rateDiscount(const ReinsurancePaymentInput& in) const;
    double rateBrokerageForTerm(const ReinsurancePaymentInput& in) const;
    double rateBrokerageForPeril(const ReinsurancePaymentInput& in) const;
    double rateExcessByAge(const ReinsurancePaymentInput& in) const;
    double rateLoading(const ReinsurancePaymentInput& in) const;
    double rateReserveForPeril(const ReinsurancePaymentInput& in) const;
    double rateDiscountForTerm(const ReinsurancePaymentInput& in) const;
    std::vector<std::string> validate(const ReinsurancePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
