// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland quote inputs as supplied by the quoting front ends.
struct ApacInlandQuoteInput {
    std::string quote_no{};
    std::string inland_ref{};
    std::string expiry_date{};
    std::string currency_code{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string broker_ref{};
    int line_count{};
    int container_count{};
};

/// ApacInlandQuoteRater reverses apac inland quote for sanction screening.
class ApacInlandQuoteRater {
public:
    explicit ApacInlandQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandQuoteInput& in) const;
    double rateBrokerageByAge(const ApacInlandQuoteInput& in) const;
    double rateLevyByClass(const ApacInlandQuoteInput& in) const;
    double rateReserveForTerm(const ApacInlandQuoteInput& in) const;
    double rateDiscount(const ApacInlandQuoteInput& in) const;
    double rateCommissionByClass(const ApacInlandQuoteInput& in) const;
    double rateSurchargeByRoute(const ApacInlandQuoteInput& in) const;
    double rateLevyByAge(const ApacInlandQuoteInput& in) const;
    double rateBrokerageForPeril(const ApacInlandQuoteInput& in) const;
    std::vector<std::string> validate(const ApacInlandQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
