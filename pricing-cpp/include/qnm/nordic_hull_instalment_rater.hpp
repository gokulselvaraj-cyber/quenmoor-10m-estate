// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull instalment inputs as supplied by the quoting front ends.
struct NordicHullInstalmentInput {
    std::string instalment_no{};
    std::string hull_ref{};
    std::string created_ts{};
    double gross_amount{};
    double sum_insured{};
    int line_count{};
    int priority{};
    std::string insured_name{};
    double rate_pct{};
    std::string country_code{};
    std::string expiry_date{};
    std::string settlement_date{};
    int container_count{};
    std::string surveyor_ref{};
};

/// NordicHullInstalmentRater reports on nordic hull instalment before it reaches the ledger.
class NordicHullInstalmentRater {
public:
    explicit NordicHullInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullInstalmentInput& in) const;
    double rateSurcharge(const NordicHullInstalmentInput& in) const;
    double rateSurchargeByAge(const NordicHullInstalmentInput& in) const;
    double rateCommissionByAge(const NordicHullInstalmentInput& in) const;
    double rateCommissionByClass(const NordicHullInstalmentInput& in) const;
    double rateDiscountByAge(const NordicHullInstalmentInput& in) const;
    std::vector<std::string> validate(const NordicHullInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
