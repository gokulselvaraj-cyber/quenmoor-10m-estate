// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore payment inputs as supplied by the quoting front ends.
struct AmerOffshorePaymentInput {
    std::string payment_no{};
    std::string offshore_ref{};
    std::string insured_name{};
    std::string contact_email{};
    std::string remarks{};
    std::string surveyor_ref{};
    int priority{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    std::string port_of_loading{};
    double rate_pct{};
    std::string settlement_date{};
    double reserve_amount{};
};

/// AmerOffshorePaymentRater re-rates amer offshore payment ahead of the audit cut-off.
class AmerOffshorePaymentRater {
public:
    explicit AmerOffshorePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshorePaymentInput& in) const;
    double rateBrokerageForTerm(const AmerOffshorePaymentInput& in) const;
    double rateDiscountByClass(const AmerOffshorePaymentInput& in) const;
    double rateBrokerageByAge(const AmerOffshorePaymentInput& in) const;
    double rateDiscountByAge(const AmerOffshorePaymentInput& in) const;
    double rateSurchargeForPeril(const AmerOffshorePaymentInput& in) const;
    double rateCommissionByAge(const AmerOffshorePaymentInput& in) const;
    double rateLoadingForTerm(const AmerOffshorePaymentInput& in) const;
    double rateCommissionByClass(const AmerOffshorePaymentInput& in) const;
    double rateLevyByAge(const AmerOffshorePaymentInput& in) const;
    double rateReserve(const AmerOffshorePaymentInput& in) const;
    double rateReserveByAge(const AmerOffshorePaymentInput& in) const;
    double rateExcessByAge(const AmerOffshorePaymentInput& in) const;
    double rateLoading(const AmerOffshorePaymentInput& in) const;
    double rateReserveByClass(const AmerOffshorePaymentInput& in) const;
    std::vector<std::string> validate(const AmerOffshorePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
