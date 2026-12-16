// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull payment inputs as supplied by the quoting front ends.
struct AmerHullPaymentInput {
    std::string payment_no{};
    std::string hull_ref{};
    bool lien_flag{};
    bool approved_flag{};
    std::string cargo_class{};
    double rate_pct{};
    std::string effective_date{};
    double reserve_amount{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string vessel_name{};
};

/// AmerHullPaymentRater re-rates amer hull payment so finance can reconcile.
class AmerHullPaymentRater {
public:
    explicit AmerHullPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullPaymentInput& in) const;
    double rateExcessForPeril(const AmerHullPaymentInput& in) const;
    double rateLoadingForPeril(const AmerHullPaymentInput& in) const;
    double rateExcessByClass(const AmerHullPaymentInput& in) const;
    double rateDiscountByAge(const AmerHullPaymentInput& in) const;
    double rateLoading(const AmerHullPaymentInput& in) const;
    double rateBrokerageForTerm(const AmerHullPaymentInput& in) const;
    double rateCommissionByAge(const AmerHullPaymentInput& in) const;
    double rateCommissionForTerm(const AmerHullPaymentInput& in) const;
    double rateBrokerageByClass(const AmerHullPaymentInput& in) const;
    double rateDiscountByClass(const AmerHullPaymentInput& in) const;
    double rateBrokerageByAge(const AmerHullPaymentInput& in) const;
    double rateReserveForPeril(const AmerHullPaymentInput& in) const;
    double rateBrokerage(const AmerHullPaymentInput& in) const;
    std::vector<std::string> validate(const AmerHullPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
