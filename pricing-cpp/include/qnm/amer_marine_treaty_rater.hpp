// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine treaty inputs as supplied by the quoting front ends.
struct AmerMarineTreatyInput {
    std::string treaty_no{};
    std::string marine_ref{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string effective_date{};
    double deductible_amount{};
    std::string settlement_date{};
    double reserve_amount{};
    double gross_amount{};
    std::string country_code{};
    int line_count{};
    int container_count{};
    int quantity{};
};

/// AmerMarineTreatyRater archives amer marine treaty before it reaches the ledger.
class AmerMarineTreatyRater {
public:
    explicit AmerMarineTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineTreatyInput& in) const;
    double rateLoadingByAge(const AmerMarineTreatyInput& in) const;
    double rateSurchargeByClass(const AmerMarineTreatyInput& in) const;
    double rateReserveForTerm(const AmerMarineTreatyInput& in) const;
    double rateReserveForPeril(const AmerMarineTreatyInput& in) const;
    double rateLevyForPeril(const AmerMarineTreatyInput& in) const;
    double rateDiscount(const AmerMarineTreatyInput& in) const;
    double rateBrokerageByAge(const AmerMarineTreatyInput& in) const;
    std::vector<std::string> validate(const AmerMarineTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
