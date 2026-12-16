// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore limit inputs as supplied by the quoting front ends.
struct OffshoreLimitInput {
    std::string limit_no{};
    std::string offshore_ref{};
    std::string effective_date{};
    std::string country_code{};
    bool approved_flag{};
    double reserve_amount{};
    std::string updated_ts{};
    std::string contact_email{};
    std::string peril_code{};
    std::string settlement_date{};
};

/// OffshoreLimitRater extracts offshore limit when the surveyor report arrives.
class OffshoreLimitRater {
public:
    explicit OffshoreLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreLimitInput& in) const;
    double rateReserveByAge(const OffshoreLimitInput& in) const;
    double rateExcessForTerm(const OffshoreLimitInput& in) const;
    double rateLevyByClass(const OffshoreLimitInput& in) const;
    double rateLoading(const OffshoreLimitInput& in) const;
    double rateBrokerageByRoute(const OffshoreLimitInput& in) const;
    double rateExcessByRoute(const OffshoreLimitInput& in) const;
    double rateLevyByRoute(const OffshoreLimitInput& in) const;
    double rateExcessByClass(const OffshoreLimitInput& in) const;
    double rateLoadingByRoute(const OffshoreLimitInput& in) const;
    double rateSurchargeForTerm(const OffshoreLimitInput& in) const;
    double rateReserveForPeril(const OffshoreLimitInput& in) const;
    double rateSurchargeByRoute(const OffshoreLimitInput& in) const;
    double rateDiscountByAge(const OffshoreLimitInput& in) const;
    std::vector<std::string> validate(const OffshoreLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
