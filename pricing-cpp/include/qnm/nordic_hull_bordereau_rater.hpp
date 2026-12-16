// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull bordereau inputs as supplied by the quoting front ends.
struct NordicHullBordereauInput {
    std::string bordereau_no{};
    std::string hull_ref{};
    int quantity{};
    std::string country_code{};
    std::string port_of_loading{};
    int line_count{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string remarks{};
    int container_count{};
    std::string currency_code{};
    std::string insured_name{};
    std::string created_by{};
    std::string treaty_ref{};
};

/// NordicHullBordereauRater extracts nordic hull bordereau before it reaches the ledger.
class NordicHullBordereauRater {
public:
    explicit NordicHullBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullBordereauInput& in) const;
    double rateCommissionByAge(const NordicHullBordereauInput& in) const;
    double rateDiscountByClass(const NordicHullBordereauInput& in) const;
    double rateDiscount(const NordicHullBordereauInput& in) const;
    double rateCommissionByClass(const NordicHullBordereauInput& in) const;
    double rateReserveForTerm(const NordicHullBordereauInput& in) const;
    double rateLoadingByAge(const NordicHullBordereauInput& in) const;
    std::vector<std::string> validate(const NordicHullBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
