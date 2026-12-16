// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull accumulation inputs as supplied by the quoting front ends.
struct GulfHullAccumulationInput {
    std::string accumulation_no{};
    std::string hull_ref{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string currency_code{};
    int priority{};
    std::string country_code{};
    std::string insured_name{};
    double gross_amount{};
    std::string voyage_ref{};
};

/// GulfHullAccumulationRater reports on gulf hull accumulation after the broker amends the slip.
class GulfHullAccumulationRater {
public:
    explicit GulfHullAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullAccumulationInput& in) const;
    double rateLevyByRoute(const GulfHullAccumulationInput& in) const;
    double rateCommissionForPeril(const GulfHullAccumulationInput& in) const;
    double rateExcessForTerm(const GulfHullAccumulationInput& in) const;
    double rateReserveByRoute(const GulfHullAccumulationInput& in) const;
    double rateLevy(const GulfHullAccumulationInput& in) const;
    double rateSurchargeByClass(const GulfHullAccumulationInput& in) const;
    double rateBrokerage(const GulfHullAccumulationInput& in) const;
    double rateCommissionByClass(const GulfHullAccumulationInput& in) const;
    double rateSurchargeByRoute(const GulfHullAccumulationInput& in) const;
    double rateSurchargeForTerm(const GulfHullAccumulationInput& in) const;
    double rateLevyForPeril(const GulfHullAccumulationInput& in) const;
    double rateSurchargeByAge(const GulfHullAccumulationInput& in) const;
    double rateReserveForPeril(const GulfHullAccumulationInput& in) const;
    std::vector<std::string> validate(const GulfHullAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
