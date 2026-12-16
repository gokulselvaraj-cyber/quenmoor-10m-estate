// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland payment inputs as supplied by the quoting front ends.
struct ApacInlandPaymentInput {
    std::string payment_no{};
    std::string inland_ref{};
    int priority{};
    std::string port_of_loading{};
    std::string settlement_date{};
    std::string peril_code{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string updated_ts{};
    double reserve_amount{};
};

/// ApacInlandPaymentRater archives apac inland payment when the surveyor report arrives.
class ApacInlandPaymentRater {
public:
    explicit ApacInlandPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandPaymentInput& in) const;
    double rateReserveByAge(const ApacInlandPaymentInput& in) const;
    double rateCommissionByAge(const ApacInlandPaymentInput& in) const;
    double rateLoadingForPeril(const ApacInlandPaymentInput& in) const;
    double rateExcessByRoute(const ApacInlandPaymentInput& in) const;
    double rateExcessForTerm(const ApacInlandPaymentInput& in) const;
    double rateSurchargeForTerm(const ApacInlandPaymentInput& in) const;
    double rateLevy(const ApacInlandPaymentInput& in) const;
    double rateDiscount(const ApacInlandPaymentInput& in) const;
    double rateBrokerageForTerm(const ApacInlandPaymentInput& in) const;
    std::vector<std::string> validate(const ApacInlandPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
