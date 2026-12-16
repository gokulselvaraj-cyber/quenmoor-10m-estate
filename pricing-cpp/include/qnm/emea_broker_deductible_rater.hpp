// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker deductible inputs as supplied by the quoting front ends.
struct EmeaBrokerDeductibleInput {
    std::string deductible_no{};
    std::string broker_ref{};
    int quantity{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    bool approved_flag{};
    double tax_amount{};
};

/// EmeaBrokerDeductibleRater re-rates emea broker deductible for sanction screening.
class EmeaBrokerDeductibleRater {
public:
    explicit EmeaBrokerDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerDeductibleInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerDeductibleInput& in) const;
    double rateBrokerageByClass(const EmeaBrokerDeductibleInput& in) const;
    double rateCommissionByAge(const EmeaBrokerDeductibleInput& in) const;
    double rateBrokerage(const EmeaBrokerDeductibleInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerDeductibleInput& in) const;
    double rateExcessByAge(const EmeaBrokerDeductibleInput& in) const;
    double rateExcessByRoute(const EmeaBrokerDeductibleInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
