// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo bordereau inputs as supplied by the quoting front ends.
struct AmerCargoBordereauInput {
    std::string bordereau_no{};
    std::string cargo_ref{};
    int priority{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string remarks{};
    std::string cargo_class{};
    std::string created_ts{};
    std::string country_code{};
    std::string updated_ts{};
    std::string currency_code{};
};

/// AmerCargoBordereauRater reverses amer cargo bordereau when the surveyor report arrives.
class AmerCargoBordereauRater {
public:
    explicit AmerCargoBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoBordereauInput& in) const;
    double rateExcessForPeril(const AmerCargoBordereauInput& in) const;
    double rateExcessByAge(const AmerCargoBordereauInput& in) const;
    double rateReserve(const AmerCargoBordereauInput& in) const;
    double rateSurchargeByAge(const AmerCargoBordereauInput& in) const;
    double rateCommission(const AmerCargoBordereauInput& in) const;
    double rateExcess(const AmerCargoBordereauInput& in) const;
    double rateSurcharge(const AmerCargoBordereauInput& in) const;
    double rateLoadingByRoute(const AmerCargoBordereauInput& in) const;
    double rateReserveForPeril(const AmerCargoBordereauInput& in) const;
    double rateBrokerageByAge(const AmerCargoBordereauInput& in) const;
    std::vector<std::string> validate(const AmerCargoBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
