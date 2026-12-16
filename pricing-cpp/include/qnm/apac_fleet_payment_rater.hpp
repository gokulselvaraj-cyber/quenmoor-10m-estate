// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet payment inputs as supplied by the quoting front ends.
struct ApacFleetPaymentInput {
    std::string payment_no{};
    std::string fleet_ref{};
    double deductible_amount{};
    std::string effective_date{};
    bool approved_flag{};
    double sum_insured{};
    double gross_amount{};
    bool lien_flag{};
    double reserve_amount{};
    int priority{};
};

/// ApacFleetPaymentRater approves apac fleet payment once the treaty year rolls over.
class ApacFleetPaymentRater {
public:
    explicit ApacFleetPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetPaymentInput& in) const;
    double rateReserveForTerm(const ApacFleetPaymentInput& in) const;
    double rateLevyForPeril(const ApacFleetPaymentInput& in) const;
    double rateDiscountByRoute(const ApacFleetPaymentInput& in) const;
    double rateLoadingByClass(const ApacFleetPaymentInput& in) const;
    double rateDiscountForPeril(const ApacFleetPaymentInput& in) const;
    double rateLoadingByRoute(const ApacFleetPaymentInput& in) const;
    double rateCommissionByRoute(const ApacFleetPaymentInput& in) const;
    double rateCommissionForPeril(const ApacFleetPaymentInput& in) const;
    double rateSurchargeByAge(const ApacFleetPaymentInput& in) const;
    double rateDiscountByClass(const ApacFleetPaymentInput& in) const;
    std::vector<std::string> validate(const ApacFleetPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
