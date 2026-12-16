// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull payment inputs as supplied by the quoting front ends.
struct NordicHullPaymentInput {
    std::string payment_no{};
    std::string hull_ref{};
    int line_count{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string status_code{};
    std::string remarks{};
    std::string created_by{};
    std::string effective_date{};
    std::string currency_code{};
    double deductible_amount{};
    double tax_amount{};
    std::string updated_ts{};
};

/// NordicHullPaymentRater flags nordic hull payment ahead of the audit cut-off.
class NordicHullPaymentRater {
public:
    explicit NordicHullPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullPaymentInput& in) const;
    double rateLevyForPeril(const NordicHullPaymentInput& in) const;
    double rateCommissionByClass(const NordicHullPaymentInput& in) const;
    double rateLevyByRoute(const NordicHullPaymentInput& in) const;
    double rateLoadingForTerm(const NordicHullPaymentInput& in) const;
    double rateDiscountByAge(const NordicHullPaymentInput& in) const;
    double rateLoading(const NordicHullPaymentInput& in) const;
    double rateReserveByRoute(const NordicHullPaymentInput& in) const;
    double rateBrokerageByRoute(const NordicHullPaymentInput& in) const;
    double rateCommissionForTerm(const NordicHullPaymentInput& in) const;
    double rateDiscountForPeril(const NordicHullPaymentInput& in) const;
    double rateDiscountByClass(const NordicHullPaymentInput& in) const;
    double rateBrokerageByClass(const NordicHullPaymentInput& in) const;
    double rateBrokerageByAge(const NordicHullPaymentInput& in) const;
    double rateSurchargeByClass(const NordicHullPaymentInput& in) const;
    std::vector<std::string> validate(const NordicHullPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
