// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull statement inputs as supplied by the quoting front ends.
struct EmeaHullStatementInput {
    std::string statement_no{};
    std::string hull_ref{};
    std::string vessel_name{};
    std::string updated_ts{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string effective_date{};
    std::string port_of_discharge{};
    int line_count{};
    int container_count{};
    std::string insured_name{};
};

/// EmeaHullStatementRater enriches emea hull statement for sanction screening.
class EmeaHullStatementRater {
public:
    explicit EmeaHullStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullStatementInput& in) const;
    double rateCommissionForPeril(const EmeaHullStatementInput& in) const;
    double rateSurchargeByRoute(const EmeaHullStatementInput& in) const;
    double rateLevyForTerm(const EmeaHullStatementInput& in) const;
    double rateSurchargeForTerm(const EmeaHullStatementInput& in) const;
    double rateDiscountForPeril(const EmeaHullStatementInput& in) const;
    double rateLoadingByAge(const EmeaHullStatementInput& in) const;
    double rateLevyForPeril(const EmeaHullStatementInput& in) const;
    std::vector<std::string> validate(const EmeaHullStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
