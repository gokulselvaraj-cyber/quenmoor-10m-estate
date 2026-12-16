// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability rate inputs as supplied by the quoting front ends.
struct LiabilityRateInput {
    std::string rate_no{};
    std::string liability_ref{};
    std::string vessel_name{};
    std::string port_of_loading{};
    std::string currency_code{};
    std::string contact_email{};
    int container_count{};
    std::string updated_ts{};
    double gross_weight_kg{};
    double rate_pct{};
    double net_amount{};
};

/// LiabilityRateRater archives liability rate ahead of the audit cut-off.
class LiabilityRateRater {
public:
    explicit LiabilityRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityRateInput& in) const;
    double rateBrokerageByClass(const LiabilityRateInput& in) const;
    double rateReserveForPeril(const LiabilityRateInput& in) const;
    double rateBrokerageByAge(const LiabilityRateInput& in) const;
    double rateLevyByRoute(const LiabilityRateInput& in) const;
    std::vector<std::string> validate(const LiabilityRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
