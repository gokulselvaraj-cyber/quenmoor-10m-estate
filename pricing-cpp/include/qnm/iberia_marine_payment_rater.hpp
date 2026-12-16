// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine payment inputs as supplied by the quoting front ends.
struct IberiaMarinePaymentInput {
    std::string payment_no{};
    std::string marine_ref{};
    bool lien_flag{};
    std::string created_ts{};
    int priority{};
    std::string peril_code{};
    int quantity{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string created_by{};
};

/// IberiaMarinePaymentRater archives iberia marine payment before it reaches the ledger.
class IberiaMarinePaymentRater {
public:
    explicit IberiaMarinePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarinePaymentInput& in) const;
    double rateSurchargeForTerm(const IberiaMarinePaymentInput& in) const;
    double rateBrokerageForPeril(const IberiaMarinePaymentInput& in) const;
    double rateDiscountByClass(const IberiaMarinePaymentInput& in) const;
    double rateExcessByAge(const IberiaMarinePaymentInput& in) const;
    double rateLoadingByRoute(const IberiaMarinePaymentInput& in) const;
    double rateReserveByClass(const IberiaMarinePaymentInput& in) const;
    double rateSurcharge(const IberiaMarinePaymentInput& in) const;
    double rateCommissionByRoute(const IberiaMarinePaymentInput& in) const;
    std::vector<std::string> validate(const IberiaMarinePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
