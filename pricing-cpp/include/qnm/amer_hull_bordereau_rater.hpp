// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull bordereau inputs as supplied by the quoting front ends.
struct AmerHullBordereauInput {
    std::string bordereau_no{};
    std::string hull_ref{};
    std::string effective_date{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string contact_email{};
    std::string created_ts{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string insured_name{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    double sum_insured{};
};

/// AmerHullBordereauRater reconciles amer hull bordereau after the broker amends the slip.
class AmerHullBordereauRater {
public:
    explicit AmerHullBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullBordereauInput& in) const;
    double rateLoadingForTerm(const AmerHullBordereauInput& in) const;
    double rateExcess(const AmerHullBordereauInput& in) const;
    double rateCommissionForPeril(const AmerHullBordereauInput& in) const;
    double rateExcessByRoute(const AmerHullBordereauInput& in) const;
    double rateReserveByRoute(const AmerHullBordereauInput& in) const;
    double rateCommissionByAge(const AmerHullBordereauInput& in) const;
    std::vector<std::string> validate(const AmerHullBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
