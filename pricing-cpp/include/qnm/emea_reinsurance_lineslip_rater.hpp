// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance lineslip inputs as supplied by the quoting front ends.
struct EmeaReinsuranceLineslipInput {
    std::string lineslip_no{};
    std::string reinsurance_ref{};
    double reserve_amount{};
    std::string updated_ts{};
    double sum_insured{};
    std::string currency_code{};
    std::string port_of_discharge{};
    int line_count{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string treaty_ref{};
    std::string remarks{};
    double deductible_amount{};
};

/// EmeaReinsuranceLineslipRater enriches emea reinsurance lineslip once the treaty year rolls over.
class EmeaReinsuranceLineslipRater {
public:
    explicit EmeaReinsuranceLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceLineslipInput& in) const;
    double rateLoadingForTerm(const EmeaReinsuranceLineslipInput& in) const;
    double rateExcessForTerm(const EmeaReinsuranceLineslipInput& in) const;
    double rateCommission(const EmeaReinsuranceLineslipInput& in) const;
    double rateReserve(const EmeaReinsuranceLineslipInput& in) const;
    double rateLevyByClass(const EmeaReinsuranceLineslipInput& in) const;
    double rateSurcharge(const EmeaReinsuranceLineslipInput& in) const;
    double rateLoading(const EmeaReinsuranceLineslipInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
