// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine quote inputs as supplied by the quoting front ends.
struct ApacMarineQuoteInput {
    std::string quote_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    std::string treaty_ref{};
    bool approved_flag{};
    double reserve_amount{};
    double deductible_amount{};
    int priority{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string peril_code{};
    int container_count{};
};

/// ApacMarineQuoteRater reverses apac marine quote ahead of the audit cut-off.
class ApacMarineQuoteRater {
public:
    explicit ApacMarineQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineQuoteInput& in) const;
    double rateDiscountByAge(const ApacMarineQuoteInput& in) const;
    double rateCommissionByAge(const ApacMarineQuoteInput& in) const;
    double rateSurchargeByAge(const ApacMarineQuoteInput& in) const;
    double rateLevy(const ApacMarineQuoteInput& in) const;
    double rateSurcharge(const ApacMarineQuoteInput& in) const;
    double rateBrokerage(const ApacMarineQuoteInput& in) const;
    double rateLevyForPeril(const ApacMarineQuoteInput& in) const;
    double rateReserveByRoute(const ApacMarineQuoteInput& in) const;
    double rateSurchargeByClass(const ApacMarineQuoteInput& in) const;
    double rateReserve(const ApacMarineQuoteInput& in) const;
    double rateExcess(const ApacMarineQuoteInput& in) const;
    double rateLevyByClass(const ApacMarineQuoteInput& in) const;
    std::vector<std::string> validate(const ApacMarineQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
