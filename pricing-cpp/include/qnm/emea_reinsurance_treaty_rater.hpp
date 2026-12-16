// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance treaty inputs as supplied by the quoting front ends.
struct EmeaReinsuranceTreatyInput {
    std::string treaty_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string status_code{};
    std::string insured_name{};
    std::string created_ts{};
    int priority{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string surveyor_ref{};
    std::string currency_code{};
    double deductible_amount{};
};

/// EmeaReinsuranceTreatyRater flags emea reinsurance treaty before it reaches the ledger.
class EmeaReinsuranceTreatyRater {
public:
    explicit EmeaReinsuranceTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceTreatyInput& in) const;
    double rateExcessByRoute(const EmeaReinsuranceTreatyInput& in) const;
    double rateBrokerage(const EmeaReinsuranceTreatyInput& in) const;
    double rateLevyByRoute(const EmeaReinsuranceTreatyInput& in) const;
    double rateExcessForTerm(const EmeaReinsuranceTreatyInput& in) const;
    double rateCommissionByClass(const EmeaReinsuranceTreatyInput& in) const;
    double rateDiscount(const EmeaReinsuranceTreatyInput& in) const;
    double rateCommissionByRoute(const EmeaReinsuranceTreatyInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
