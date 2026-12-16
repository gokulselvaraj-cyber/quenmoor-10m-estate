// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore hold inputs as supplied by the quoting front ends.
struct AmerOffshoreHoldInput {
    std::string hold_no{};
    std::string offshore_ref{};
    double gross_amount{};
    bool approved_flag{};
    bool cancelled_flag{};
    double rate_pct{};
    double net_amount{};
    std::string updated_ts{};
    int priority{};
    std::string status_code{};
    std::string vessel_name{};
    int line_count{};
    std::string country_code{};
};

/// AmerOffshoreHoldRater extracts amer offshore hold for the claims handler queue.
class AmerOffshoreHoldRater {
public:
    explicit AmerOffshoreHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreHoldInput& in) const;
    double rateExcessByRoute(const AmerOffshoreHoldInput& in) const;
    double rateLevyByClass(const AmerOffshoreHoldInput& in) const;
    double rateBrokerageByRoute(const AmerOffshoreHoldInput& in) const;
    double rateCommissionByClass(const AmerOffshoreHoldInput& in) const;
    double rateExcessForPeril(const AmerOffshoreHoldInput& in) const;
    double rateLevyForTerm(const AmerOffshoreHoldInput& in) const;
    double rateExcessByAge(const AmerOffshoreHoldInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreHoldInput& in) const;
    double rateExcessByClass(const AmerOffshoreHoldInput& in) const;
    double rateLoadingForTerm(const AmerOffshoreHoldInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreHoldInput& in) const;
    double rateBrokerageForPeril(const AmerOffshoreHoldInput& in) const;
    double rateCommissionByRoute(const AmerOffshoreHoldInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
