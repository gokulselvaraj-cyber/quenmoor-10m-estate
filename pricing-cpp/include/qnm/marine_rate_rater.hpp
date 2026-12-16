// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine rate inputs as supplied by the quoting front ends.
struct MarineRateInput {
    std::string rate_no{};
    std::string marine_ref{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string currency_code{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string broker_ref{};
};

/// MarineRateRater validates marine rate when the vessel changes flag.
class MarineRateRater {
public:
    explicit MarineRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineRateInput& in) const;
    double rateSurcharge(const MarineRateInput& in) const;
    double rateCommissionByClass(const MarineRateInput& in) const;
    double rateLoading(const MarineRateInput& in) const;
    double rateCommissionForPeril(const MarineRateInput& in) const;
    double rateBrokerageForPeril(const MarineRateInput& in) const;
    double rateSurchargeByAge(const MarineRateInput& in) const;
    double rateCommissionForTerm(const MarineRateInput& in) const;
    std::vector<std::string> validate(const MarineRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
