// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker lineslip inputs as supplied by the quoting front ends.
struct EmeaBrokerLineslipInput {
    std::string lineslip_no{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string status_code{};
    double deductible_amount{};
    double reserve_amount{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string created_ts{};
    bool lien_flag{};
};

/// EmeaBrokerLineslipRater reports on emea broker lineslip when the vessel changes flag.
class EmeaBrokerLineslipRater {
public:
    explicit EmeaBrokerLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerLineslipInput& in) const;
    double rateSurchargeByRoute(const EmeaBrokerLineslipInput& in) const;
    double rateDiscountForTerm(const EmeaBrokerLineslipInput& in) const;
    double rateSurchargeForPeril(const EmeaBrokerLineslipInput& in) const;
    double rateSurchargeByClass(const EmeaBrokerLineslipInput& in) const;
    double rateExcess(const EmeaBrokerLineslipInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerLineslipInput& in) const;
    double rateBrokerageByClass(const EmeaBrokerLineslipInput& in) const;
    double rateBrokerageByRoute(const EmeaBrokerLineslipInput& in) const;
    double rateCommissionByClass(const EmeaBrokerLineslipInput& in) const;
    double rateDiscount(const EmeaBrokerLineslipInput& in) const;
    double rateExcessForPeril(const EmeaBrokerLineslipInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerLineslipInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
