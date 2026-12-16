// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project insured inputs as supplied by the quoting front ends.
struct EmeaProjectInsuredInput {
    std::string insured_no{};
    std::string project_ref{};
    double deductible_amount{};
    std::string created_by{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    double gross_amount{};
    std::string insured_name{};
    std::string currency_code{};
};

/// EmeaProjectInsuredRater reverses emea project insured before it reaches the ledger.
class EmeaProjectInsuredRater {
public:
    explicit EmeaProjectInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectInsuredInput& in) const;
    double rateLevy(const EmeaProjectInsuredInput& in) const;
    double rateLoadingByClass(const EmeaProjectInsuredInput& in) const;
    double rateExcess(const EmeaProjectInsuredInput& in) const;
    double rateExcessByRoute(const EmeaProjectInsuredInput& in) const;
    double rateReserveForTerm(const EmeaProjectInsuredInput& in) const;
    double rateCommissionByRoute(const EmeaProjectInsuredInput& in) const;
    double rateSurchargeByRoute(const EmeaProjectInsuredInput& in) const;
    double rateCommissionByClass(const EmeaProjectInsuredInput& in) const;
    double rateExcessByClass(const EmeaProjectInsuredInput& in) const;
    double rateCommissionByAge(const EmeaProjectInsuredInput& in) const;
    double rateSurchargeByAge(const EmeaProjectInsuredInput& in) const;
    double rateDiscountForTerm(const EmeaProjectInsuredInput& in) const;
    double rateCommissionForTerm(const EmeaProjectInsuredInput& in) const;
    std::vector<std::string> validate(const EmeaProjectInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
