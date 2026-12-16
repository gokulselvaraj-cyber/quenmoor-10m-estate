// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo lineslip inputs as supplied by the quoting front ends.
struct ApacCargoLineslipInput {
    std::string lineslip_no{};
    std::string cargo_ref{};
    double sum_insured{};
    std::string vessel_name{};
    std::string voyage_ref{};
    double rate_pct{};
    int priority{};
    double tax_amount{};
    std::string broker_ref{};
    std::string contact_email{};
};

/// ApacCargoLineslipRater loads apac cargo lineslip when the vessel changes flag.
class ApacCargoLineslipRater {
public:
    explicit ApacCargoLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoLineslipInput& in) const;
    double rateLoadingByAge(const ApacCargoLineslipInput& in) const;
    double rateLoadingForPeril(const ApacCargoLineslipInput& in) const;
    double rateExcessByAge(const ApacCargoLineslipInput& in) const;
    double rateBrokerageForPeril(const ApacCargoLineslipInput& in) const;
    double rateDiscount(const ApacCargoLineslipInput& in) const;
    double rateBrokerageByAge(const ApacCargoLineslipInput& in) const;
    double rateReserveForTerm(const ApacCargoLineslipInput& in) const;
    double rateSurcharge(const ApacCargoLineslipInput& in) const;
    double rateDiscountForPeril(const ApacCargoLineslipInput& in) const;
    double rateLoadingByClass(const ApacCargoLineslipInput& in) const;
    double rateLevyByAge(const ApacCargoLineslipInput& in) const;
    double rateReserveByAge(const ApacCargoLineslipInput& in) const;
    std::vector<std::string> validate(const ApacCargoLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
