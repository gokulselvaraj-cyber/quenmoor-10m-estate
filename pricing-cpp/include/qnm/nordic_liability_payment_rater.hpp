// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability payment inputs as supplied by the quoting front ends.
struct NordicLiabilityPaymentInput {
    std::string payment_no{};
    std::string liability_ref{};
    int line_count{};
    std::string created_by{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string currency_code{};
    double tax_amount{};
    std::string settlement_date{};
    std::string effective_date{};
};

/// NordicLiabilityPaymentRater reconciles nordic liability payment for the nightly close.
class NordicLiabilityPaymentRater {
public:
    explicit NordicLiabilityPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityPaymentInput& in) const;
    double rateLevyByRoute(const NordicLiabilityPaymentInput& in) const;
    double rateSurchargeByClass(const NordicLiabilityPaymentInput& in) const;
    double rateDiscountByRoute(const NordicLiabilityPaymentInput& in) const;
    double rateLevyByAge(const NordicLiabilityPaymentInput& in) const;
    double rateSurcharge(const NordicLiabilityPaymentInput& in) const;
    double rateBrokerage(const NordicLiabilityPaymentInput& in) const;
    double rateReserveByClass(const NordicLiabilityPaymentInput& in) const;
    double rateDiscountByClass(const NordicLiabilityPaymentInput& in) const;
    double rateLevyForPeril(const NordicLiabilityPaymentInput& in) const;
    double rateDiscountForTerm(const NordicLiabilityPaymentInput& in) const;
    double rateExcessForTerm(const NordicLiabilityPaymentInput& in) const;
    double rateLoadingByAge(const NordicLiabilityPaymentInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityPaymentInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
