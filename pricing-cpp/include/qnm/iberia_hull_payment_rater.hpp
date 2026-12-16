// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull payment inputs as supplied by the quoting front ends.
struct IberiaHullPaymentInput {
    std::string payment_no{};
    std::string hull_ref{};
    std::string insured_name{};
    std::string currency_code{};
    double sum_insured{};
    std::string contact_email{};
    double gross_weight_kg{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string settlement_date{};
    bool lien_flag{};
    int line_count{};
};

/// IberiaHullPaymentRater posts iberia hull payment when the vessel changes flag.
class IberiaHullPaymentRater {
public:
    explicit IberiaHullPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullPaymentInput& in) const;
    double rateExcessByRoute(const IberiaHullPaymentInput& in) const;
    double rateLevyByRoute(const IberiaHullPaymentInput& in) const;
    double rateDiscountByRoute(const IberiaHullPaymentInput& in) const;
    double rateSurchargeForTerm(const IberiaHullPaymentInput& in) const;
    double rateDiscount(const IberiaHullPaymentInput& in) const;
    double rateReserveByRoute(const IberiaHullPaymentInput& in) const;
    double rateReserve(const IberiaHullPaymentInput& in) const;
    double rateLoadingForTerm(const IberiaHullPaymentInput& in) const;
    std::vector<std::string> validate(const IberiaHullPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
