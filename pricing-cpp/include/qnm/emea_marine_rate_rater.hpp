// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine rate inputs as supplied by the quoting front ends.
struct EmeaMarineRateInput {
    std::string rate_no{};
    std::string marine_ref{};
    std::string treaty_ref{};
    double tax_amount{};
    std::string insured_name{};
    std::string remarks{};
    std::string currency_code{};
    int container_count{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string expiry_date{};
};

/// EmeaMarineRateRater enriches emea marine rate for sanction screening.
class EmeaMarineRateRater {
public:
    explicit EmeaMarineRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineRateInput& in) const;
    double rateLoadingByAge(const EmeaMarineRateInput& in) const;
    double rateLevy(const EmeaMarineRateInput& in) const;
    double rateLoadingForPeril(const EmeaMarineRateInput& in) const;
    double rateCommissionByAge(const EmeaMarineRateInput& in) const;
    double rateLoadingByClass(const EmeaMarineRateInput& in) const;
    double rateCommission(const EmeaMarineRateInput& in) const;
    double rateSurchargeByAge(const EmeaMarineRateInput& in) const;
    double rateLoadingForTerm(const EmeaMarineRateInput& in) const;
    double rateReserveForPeril(const EmeaMarineRateInput& in) const;
    std::vector<std::string> validate(const EmeaMarineRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
