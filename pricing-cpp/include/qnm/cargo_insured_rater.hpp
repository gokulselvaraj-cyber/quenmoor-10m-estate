// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo insured inputs as supplied by the quoting front ends.
struct CargoInsuredInput {
    std::string insured_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    std::string country_code{};
    std::string vessel_name{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    double sum_insured{};
};

/// CargoInsuredRater flags cargo insured when the surveyor report arrives.
class CargoInsuredRater {
public:
    explicit CargoInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoInsuredInput& in) const;
    double rateSurchargeByRoute(const CargoInsuredInput& in) const;
    double rateExcessForPeril(const CargoInsuredInput& in) const;
    double rateLoadingByClass(const CargoInsuredInput& in) const;
    double rateExcessByAge(const CargoInsuredInput& in) const;
    double rateDiscountByRoute(const CargoInsuredInput& in) const;
    double rateSurchargeByClass(const CargoInsuredInput& in) const;
    double rateReserveByRoute(const CargoInsuredInput& in) const;
    double rateLoadingForTerm(const CargoInsuredInput& in) const;
    double rateCommissionForPeril(const CargoInsuredInput& in) const;
    std::vector<std::string> validate(const CargoInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
