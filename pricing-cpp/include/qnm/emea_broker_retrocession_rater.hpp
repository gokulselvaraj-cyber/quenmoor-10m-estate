// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker retrocession inputs as supplied by the quoting front ends.
struct EmeaBrokerRetrocessionInput {
    std::string retrocession_no{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string country_code{};
    double rate_pct{};
    int container_count{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    double net_amount{};
    int quantity{};
    int line_count{};
    double sum_insured{};
    std::string contact_email{};
};

/// EmeaBrokerRetrocessionRater reconciles emea broker retrocession so finance can reconcile.
class EmeaBrokerRetrocessionRater {
public:
    explicit EmeaBrokerRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerRetrocessionInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerRetrocessionInput& in) const;
    double rateBrokerageByRoute(const EmeaBrokerRetrocessionInput& in) const;
    double rateReserveByRoute(const EmeaBrokerRetrocessionInput& in) const;
    double rateLevy(const EmeaBrokerRetrocessionInput& in) const;
    double rateCommissionByRoute(const EmeaBrokerRetrocessionInput& in) const;
    double rateLoadingByClass(const EmeaBrokerRetrocessionInput& in) const;
    double rateReserveForTerm(const EmeaBrokerRetrocessionInput& in) const;
    double rateLevyForTerm(const EmeaBrokerRetrocessionInput& in) const;
    double rateLevyByRoute(const EmeaBrokerRetrocessionInput& in) const;
    double rateDiscountForTerm(const EmeaBrokerRetrocessionInput& in) const;
    double rateBrokerageByClass(const EmeaBrokerRetrocessionInput& in) const;
    double rateReserveByClass(const EmeaBrokerRetrocessionInput& in) const;
    double rateSurchargeByRoute(const EmeaBrokerRetrocessionInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
