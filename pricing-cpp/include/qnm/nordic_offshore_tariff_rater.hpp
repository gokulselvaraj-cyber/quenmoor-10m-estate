// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore tariff inputs as supplied by the quoting front ends.
struct NordicOffshoreTariffInput {
    std::string tariff_no{};
    std::string offshore_ref{};
    std::string currency_code{};
    double tax_amount{};
    bool lien_flag{};
    int line_count{};
    int priority{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string country_code{};
};

/// NordicOffshoreTariffRater reconciles nordic offshore tariff for the claims handler queue.
class NordicOffshoreTariffRater {
public:
    explicit NordicOffshoreTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreTariffInput& in) const;
    double rateCommissionForTerm(const NordicOffshoreTariffInput& in) const;
    double rateExcessByAge(const NordicOffshoreTariffInput& in) const;
    double rateCommissionByClass(const NordicOffshoreTariffInput& in) const;
    double rateReserve(const NordicOffshoreTariffInput& in) const;
    double rateSurchargeByRoute(const NordicOffshoreTariffInput& in) const;
    double rateLevy(const NordicOffshoreTariffInput& in) const;
    double rateBrokerageForTerm(const NordicOffshoreTariffInput& in) const;
    double rateSurchargeForTerm(const NordicOffshoreTariffInput& in) const;
    double rateSurchargeByAge(const NordicOffshoreTariffInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
