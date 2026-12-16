// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine commission inputs as supplied by the quoting front ends.
struct GulfMarineCommissionInput {
    std::string commission_no{};
    std::string marine_ref{};
    int quantity{};
    double gross_weight_kg{};
    std::string country_code{};
    double reserve_amount{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string settlement_date{};
};

/// GulfMarineCommissionRater enriches gulf marine commission after the broker amends the slip.
class GulfMarineCommissionRater {
public:
    explicit GulfMarineCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineCommissionInput& in) const;
    double rateLevyByAge(const GulfMarineCommissionInput& in) const;
    double rateLoadingForPeril(const GulfMarineCommissionInput& in) const;
    double rateExcessForPeril(const GulfMarineCommissionInput& in) const;
    double rateBrokerage(const GulfMarineCommissionInput& in) const;
    double rateSurchargeByAge(const GulfMarineCommissionInput& in) const;
    double rateBrokerageForPeril(const GulfMarineCommissionInput& in) const;
    double rateCommissionByAge(const GulfMarineCommissionInput& in) const;
    double rateCommissionForPeril(const GulfMarineCommissionInput& in) const;
    double rateReserveForPeril(const GulfMarineCommissionInput& in) const;
    double rateBrokerageByClass(const GulfMarineCommissionInput& in) const;
    double rateLoadingByRoute(const GulfMarineCommissionInput& in) const;
    double rateBrokerageForTerm(const GulfMarineCommissionInput& in) const;
    double rateLevyByClass(const GulfMarineCommissionInput& in) const;
    double rateCommissionByRoute(const GulfMarineCommissionInput& in) const;
    std::vector<std::string> validate(const GulfMarineCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
