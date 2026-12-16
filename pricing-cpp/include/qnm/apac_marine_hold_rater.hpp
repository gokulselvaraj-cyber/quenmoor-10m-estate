// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine hold inputs as supplied by the quoting front ends.
struct ApacMarineHoldInput {
    std::string hold_no{};
    std::string marine_ref{};
    double gross_weight_kg{};
    std::string effective_date{};
    bool approved_flag{};
    std::string insured_name{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string status_code{};
    double gross_amount{};
    std::string country_code{};
    double net_amount{};
};

/// ApacMarineHoldRater loads apac marine hold once the treaty year rolls over.
class ApacMarineHoldRater {
public:
    explicit ApacMarineHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineHoldInput& in) const;
    double rateReserveByRoute(const ApacMarineHoldInput& in) const;
    double rateLoadingForTerm(const ApacMarineHoldInput& in) const;
    double rateLevy(const ApacMarineHoldInput& in) const;
    double rateBrokerageByRoute(const ApacMarineHoldInput& in) const;
    double rateExcessByAge(const ApacMarineHoldInput& in) const;
    double rateSurchargeByClass(const ApacMarineHoldInput& in) const;
    double rateLevyForPeril(const ApacMarineHoldInput& in) const;
    double rateSurcharge(const ApacMarineHoldInput& in) const;
    double rateDiscountByClass(const ApacMarineHoldInput& in) const;
    std::vector<std::string> validate(const ApacMarineHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
