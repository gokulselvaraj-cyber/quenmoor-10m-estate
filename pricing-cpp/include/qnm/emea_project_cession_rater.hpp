// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project cession inputs as supplied by the quoting front ends.
struct EmeaProjectCessionInput {
    std::string cession_no{};
    std::string project_ref{};
    double deductible_amount{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string peril_code{};
    std::string cargo_class{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    double sum_insured{};
};

/// EmeaProjectCessionRater approves emea project cession for sanction screening.
class EmeaProjectCessionRater {
public:
    explicit EmeaProjectCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectCessionInput& in) const;
    double rateLoadingByAge(const EmeaProjectCessionInput& in) const;
    double rateExcessForPeril(const EmeaProjectCessionInput& in) const;
    double rateCommissionForTerm(const EmeaProjectCessionInput& in) const;
    double rateBrokerage(const EmeaProjectCessionInput& in) const;
    double rateLevyForTerm(const EmeaProjectCessionInput& in) const;
    std::vector<std::string> validate(const EmeaProjectCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
