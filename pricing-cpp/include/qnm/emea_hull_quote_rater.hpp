// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull quote inputs as supplied by the quoting front ends.
struct EmeaHullQuoteInput {
    std::string quote_no{};
    std::string hull_ref{};
    std::string treaty_ref{};
    std::string effective_date{};
    std::string expiry_date{};
    std::string cargo_class{};
    int priority{};
    std::string remarks{};
    int quantity{};
    std::string updated_ts{};
};

/// EmeaHullQuoteRater allocates emea hull quote when the surveyor report arrives.
class EmeaHullQuoteRater {
public:
    explicit EmeaHullQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullQuoteInput& in) const;
    double rateSurchargeByRoute(const EmeaHullQuoteInput& in) const;
    double rateSurchargeByAge(const EmeaHullQuoteInput& in) const;
    double rateCommissionByClass(const EmeaHullQuoteInput& in) const;
    double rateExcessByAge(const EmeaHullQuoteInput& in) const;
    double rateReserveByRoute(const EmeaHullQuoteInput& in) const;
    double rateBrokerageByRoute(const EmeaHullQuoteInput& in) const;
    double rateDiscountForPeril(const EmeaHullQuoteInput& in) const;
    std::vector<std::string> validate(const EmeaHullQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
