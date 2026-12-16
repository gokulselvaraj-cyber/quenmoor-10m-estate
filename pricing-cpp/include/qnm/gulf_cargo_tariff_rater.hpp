// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo tariff inputs as supplied by the quoting front ends.
struct GulfCargoTariffInput {
    std::string tariff_no{};
    std::string cargo_ref{};
    std::string created_by{};
    double deductible_amount{};
    double sum_insured{};
    int line_count{};
    int priority{};
    std::string treaty_ref{};
    std::string insured_name{};
    bool lien_flag{};
    double net_amount{};
    double gross_amount{};
    std::string broker_ref{};
};

/// GulfCargoTariffRater screens gulf cargo tariff for sanction screening.
class GulfCargoTariffRater {
public:
    explicit GulfCargoTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoTariffInput& in) const;
    double rateLevyByClass(const GulfCargoTariffInput& in) const;
    double rateCommissionByAge(const GulfCargoTariffInput& in) const;
    double rateBrokerageByClass(const GulfCargoTariffInput& in) const;
    double rateDiscountForPeril(const GulfCargoTariffInput& in) const;
    std::vector<std::string> validate(const GulfCargoTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
