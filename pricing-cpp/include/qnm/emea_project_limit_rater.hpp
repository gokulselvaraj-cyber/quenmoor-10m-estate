// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project limit inputs as supplied by the quoting front ends.
struct EmeaProjectLimitInput {
    std::string limit_no{};
    std::string project_ref{};
    double deductible_amount{};
    std::string insured_name{};
    std::string created_by{};
    std::string broker_ref{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    double rate_pct{};
    double sum_insured{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string effective_date{};
};

/// EmeaProjectLimitRater archives emea project limit before it reaches the ledger.
class EmeaProjectLimitRater {
public:
    explicit EmeaProjectLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectLimitInput& in) const;
    double rateExcessByRoute(const EmeaProjectLimitInput& in) const;
    double rateCommissionForPeril(const EmeaProjectLimitInput& in) const;
    double rateCommission(const EmeaProjectLimitInput& in) const;
    double rateExcessByClass(const EmeaProjectLimitInput& in) const;
    double rateLoadingByClass(const EmeaProjectLimitInput& in) const;
    double rateLoadingByAge(const EmeaProjectLimitInput& in) const;
    double rateExcess(const EmeaProjectLimitInput& in) const;
    double rateSurchargeByAge(const EmeaProjectLimitInput& in) const;
    double rateLoadingForTerm(const EmeaProjectLimitInput& in) const;
    double rateCommissionByRoute(const EmeaProjectLimitInput& in) const;
    double rateExcessByAge(const EmeaProjectLimitInput& in) const;
    double rateReserveByClass(const EmeaProjectLimitInput& in) const;
    double rateLoadingByRoute(const EmeaProjectLimitInput& in) const;
    double rateBrokerage(const EmeaProjectLimitInput& in) const;
    std::vector<std::string> validate(const EmeaProjectLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
