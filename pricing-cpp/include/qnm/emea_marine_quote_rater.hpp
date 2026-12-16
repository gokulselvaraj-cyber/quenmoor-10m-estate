// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine quote inputs as supplied by the quoting front ends.
struct EmeaMarineQuoteInput {
    std::string quote_no{};
    std::string marine_ref{};
    double gross_amount{};
    std::string insured_name{};
    int priority{};
    std::string port_of_loading{};
    int container_count{};
    std::string voyage_ref{};
    std::string expiry_date{};
    double tax_amount{};
    int quantity{};
    std::string broker_ref{};
};

/// EmeaMarineQuoteRater archives emea marine quote for the claims handler queue.
class EmeaMarineQuoteRater {
public:
    explicit EmeaMarineQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineQuoteInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineQuoteInput& in) const;
    double rateBrokerageForTerm(const EmeaMarineQuoteInput& in) const;
    double rateBrokerageForPeril(const EmeaMarineQuoteInput& in) const;
    double rateReserveForPeril(const EmeaMarineQuoteInput& in) const;
    double rateLoadingByRoute(const EmeaMarineQuoteInput& in) const;
    double rateExcessByClass(const EmeaMarineQuoteInput& in) const;
    double rateDiscountByClass(const EmeaMarineQuoteInput& in) const;
    double rateLevyByAge(const EmeaMarineQuoteInput& in) const;
    double rateLoadingForPeril(const EmeaMarineQuoteInput& in) const;
    double rateSurchargeForPeril(const EmeaMarineQuoteInput& in) const;
    double rateDiscountByRoute(const EmeaMarineQuoteInput& in) const;
    std::vector<std::string> validate(const EmeaMarineQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
