// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore premium inputs as supplied by the quoting front ends.
struct IberiaOffshorePremiumInput {
    std::string premium_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string surveyor_ref{};
    bool approved_flag{};
    std::string cargo_class{};
    double tax_amount{};
    std::string contact_email{};
    double reserve_amount{};
};

/// IberiaOffshorePremiumRater archives iberia offshore premium after the broker amends the slip.
class IberiaOffshorePremiumRater {
public:
    explicit IberiaOffshorePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshorePremiumInput& in) const;
    double rateReserveForTerm(const IberiaOffshorePremiumInput& in) const;
    double rateDiscountForPeril(const IberiaOffshorePremiumInput& in) const;
    double rateLoadingByRoute(const IberiaOffshorePremiumInput& in) const;
    double rateExcess(const IberiaOffshorePremiumInput& in) const;
    double rateLoading(const IberiaOffshorePremiumInput& in) const;
    std::vector<std::string> validate(const IberiaOffshorePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
