// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability settlement inputs as supplied by the quoting front ends.
struct LiabilitySettlementInput {
    std::string settlement_no{};
    std::string liability_ref{};
    std::string currency_code{};
    bool approved_flag{};
    int priority{};
    std::string port_of_loading{};
    double reserve_amount{};
    double gross_amount{};
    std::string updated_ts{};
    std::string treaty_ref{};
};

/// LiabilitySettlementRater archives liability settlement for the claims handler queue.
class LiabilitySettlementRater {
public:
    explicit LiabilitySettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilitySettlementInput& in) const;
    double rateLevy(const LiabilitySettlementInput& in) const;
    double rateBrokerageByRoute(const LiabilitySettlementInput& in) const;
    double rateLevyByClass(const LiabilitySettlementInput& in) const;
    double rateBrokerageByClass(const LiabilitySettlementInput& in) const;
    double rateExcessByClass(const LiabilitySettlementInput& in) const;
    std::vector<std::string> validate(const LiabilitySettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
