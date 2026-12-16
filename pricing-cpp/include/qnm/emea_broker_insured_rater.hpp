// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker insured inputs as supplied by the quoting front ends.
struct EmeaBrokerInsuredInput {
    std::string insured_no{};
    std::string broker_ref{};
    std::string remarks{};
    bool approved_flag{};
    double gross_weight_kg{};
    int quantity{};
    bool cancelled_flag{};
    std::string vessel_name{};
    std::string peril_code{};
    std::string port_of_discharge{};
    double reserve_amount{};
};

/// EmeaBrokerInsuredRater re-rates emea broker insured so finance can reconcile.
class EmeaBrokerInsuredRater {
public:
    explicit EmeaBrokerInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerInsuredInput& in) const;
    double rateDiscountByAge(const EmeaBrokerInsuredInput& in) const;
    double rateLevy(const EmeaBrokerInsuredInput& in) const;
    double rateExcessByRoute(const EmeaBrokerInsuredInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerInsuredInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
