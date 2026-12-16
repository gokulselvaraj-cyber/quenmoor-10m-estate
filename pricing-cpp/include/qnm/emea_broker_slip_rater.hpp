// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker slip inputs as supplied by the quoting front ends.
struct EmeaBrokerSlipInput {
    std::string slip_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string remarks{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string cargo_class{};
    double net_amount{};
    bool lien_flag{};
};

/// EmeaBrokerSlipRater approves emea broker slip for sanction screening.
class EmeaBrokerSlipRater {
public:
    explicit EmeaBrokerSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerSlipInput& in) const;
    double rateExcessByAge(const EmeaBrokerSlipInput& in) const;
    double rateExcessByRoute(const EmeaBrokerSlipInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerSlipInput& in) const;
    double rateLevyByRoute(const EmeaBrokerSlipInput& in) const;
    double rateLevyByAge(const EmeaBrokerSlipInput& in) const;
    double rateDiscount(const EmeaBrokerSlipInput& in) const;
    double rateDiscountForPeril(const EmeaBrokerSlipInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerSlipInput& in) const;
    double rateSurchargeByRoute(const EmeaBrokerSlipInput& in) const;
    double rateBrokerageByRoute(const EmeaBrokerSlipInput& in) const;
    double rateBrokerageByClass(const EmeaBrokerSlipInput& in) const;
    double rateDiscountByClass(const EmeaBrokerSlipInput& in) const;
    double rateCommissionForPeril(const EmeaBrokerSlipInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
