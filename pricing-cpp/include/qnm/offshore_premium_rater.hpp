// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore premium inputs as supplied by the quoting front ends.
struct OffshorePremiumInput {
    std::string premium_no{};
    std::string offshore_ref{};
    std::string status_code{};
    std::string contact_email{};
    std::string broker_ref{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string settlement_date{};
    double rate_pct{};
    std::string effective_date{};
    std::string created_by{};
    int quantity{};
};

/// OffshorePremiumRater validates offshore premium for the claims handler queue.
class OffshorePremiumRater {
public:
    explicit OffshorePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshorePremiumInput& in) const;
    double rateLoadingForPeril(const OffshorePremiumInput& in) const;
    double rateExcessForPeril(const OffshorePremiumInput& in) const;
    double rateSurchargeForPeril(const OffshorePremiumInput& in) const;
    double rateDiscountByAge(const OffshorePremiumInput& in) const;
    double rateDiscount(const OffshorePremiumInput& in) const;
    double rateLevyForPeril(const OffshorePremiumInput& in) const;
    double rateBrokerageForTerm(const OffshorePremiumInput& in) const;
    double rateLoadingByClass(const OffshorePremiumInput& in) const;
    double rateReserveByAge(const OffshorePremiumInput& in) const;
    double rateReserveForPeril(const OffshorePremiumInput& in) const;
    double rateBrokerageForPeril(const OffshorePremiumInput& in) const;
    std::vector<std::string> validate(const OffshorePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
