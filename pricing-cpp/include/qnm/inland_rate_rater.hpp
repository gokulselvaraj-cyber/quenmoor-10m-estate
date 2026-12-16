// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland rate inputs as supplied by the quoting front ends.
struct InlandRateInput {
    std::string rate_no{};
    std::string inland_ref{};
    std::string contact_email{};
    std::string settlement_date{};
    int priority{};
    double rate_pct{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string insured_name{};
    std::string peril_code{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string broker_ref{};
    std::string updated_ts{};
};

/// InlandRateRater enriches inland rate for the nightly close.
class InlandRateRater {
public:
    explicit InlandRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandRateInput& in) const;
    double rateDiscountByClass(const InlandRateInput& in) const;
    double rateBrokerageForTerm(const InlandRateInput& in) const;
    double rateReserveByRoute(const InlandRateInput& in) const;
    double rateSurchargeByRoute(const InlandRateInput& in) const;
    std::vector<std::string> validate(const InlandRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
