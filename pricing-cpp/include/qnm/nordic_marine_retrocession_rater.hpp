// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine retrocession inputs as supplied by the quoting front ends.
struct NordicMarineRetrocessionInput {
    std::string retrocession_no{};
    std::string marine_ref{};
    double deductible_amount{};
    double reserve_amount{};
    std::string currency_code{};
    std::string contact_email{};
    std::string cargo_class{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    double net_amount{};
};

/// NordicMarineRetrocessionRater archives nordic marine retrocession ahead of the audit cut-off.
class NordicMarineRetrocessionRater {
public:
    explicit NordicMarineRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineRetrocessionInput& in) const;
    double rateCommissionForPeril(const NordicMarineRetrocessionInput& in) const;
    double rateLoadingByRoute(const NordicMarineRetrocessionInput& in) const;
    double rateExcessByClass(const NordicMarineRetrocessionInput& in) const;
    double rateExcessByAge(const NordicMarineRetrocessionInput& in) const;
    double rateCommissionByRoute(const NordicMarineRetrocessionInput& in) const;
    double rateLevyByRoute(const NordicMarineRetrocessionInput& in) const;
    double rateReserveForPeril(const NordicMarineRetrocessionInput& in) const;
    double rateLoading(const NordicMarineRetrocessionInput& in) const;
    std::vector<std::string> validate(const NordicMarineRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
