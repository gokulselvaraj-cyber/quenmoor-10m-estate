// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine treaty inputs as supplied by the quoting front ends.
struct EmeaMarineTreatyInput {
    std::string treaty_no{};
    std::string marine_ref{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string broker_ref{};
    std::string country_code{};
    std::string currency_code{};
    double tax_amount{};
    bool approved_flag{};
    std::string effective_date{};
};

/// EmeaMarineTreatyRater extracts emea marine treaty before it reaches the ledger.
class EmeaMarineTreatyRater {
public:
    explicit EmeaMarineTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineTreatyInput& in) const;
    double rateExcessForPeril(const EmeaMarineTreatyInput& in) const;
    double rateLevyByRoute(const EmeaMarineTreatyInput& in) const;
    double rateBrokerage(const EmeaMarineTreatyInput& in) const;
    double rateSurchargeByAge(const EmeaMarineTreatyInput& in) const;
    double rateExcessForTerm(const EmeaMarineTreatyInput& in) const;
    double rateExcess(const EmeaMarineTreatyInput& in) const;
    double rateLoadingForPeril(const EmeaMarineTreatyInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineTreatyInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineTreatyInput& in) const;
    double rateExcessByClass(const EmeaMarineTreatyInput& in) const;
    std::vector<std::string> validate(const EmeaMarineTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
