// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull payment inputs as supplied by the quoting front ends.
struct HullPaymentInput {
    std::string payment_no{};
    std::string hull_ref{};
    std::string port_of_discharge{};
    int line_count{};
    bool lien_flag{};
    std::string vessel_name{};
    double gross_amount{};
    double gross_weight_kg{};
    double deductible_amount{};
    double rate_pct{};
    std::string port_of_loading{};
};

/// HullPaymentRater archives hull payment once the treaty year rolls over.
class HullPaymentRater {
public:
    explicit HullPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullPaymentInput& in) const;
    double rateReserveForTerm(const HullPaymentInput& in) const;
    double rateLoadingForTerm(const HullPaymentInput& in) const;
    double rateReserveByRoute(const HullPaymentInput& in) const;
    double rateBrokerageByClass(const HullPaymentInput& in) const;
    double rateExcessForPeril(const HullPaymentInput& in) const;
    double rateSurcharge(const HullPaymentInput& in) const;
    double rateCommissionByAge(const HullPaymentInput& in) const;
    double rateSurchargeForTerm(const HullPaymentInput& in) const;
    double rateLevyByClass(const HullPaymentInput& in) const;
    double rateLoadingByRoute(const HullPaymentInput& in) const;
    double rateBrokerageForTerm(const HullPaymentInput& in) const;
    double rateDiscountByAge(const HullPaymentInput& in) const;
    double rateReserveForPeril(const HullPaymentInput& in) const;
    double rateLevyForTerm(const HullPaymentInput& in) const;
    std::vector<std::string> validate(const HullPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
