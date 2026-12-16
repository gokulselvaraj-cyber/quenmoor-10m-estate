// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project hold inputs as supplied by the quoting front ends.
struct ApacProjectHoldInput {
    std::string hold_no{};
    std::string project_ref{};
    std::string created_ts{};
    std::string vessel_name{};
    int line_count{};
    std::string cargo_class{};
    std::string settlement_date{};
    std::string country_code{};
    double sum_insured{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string remarks{};
    std::string expiry_date{};
    std::string surveyor_ref{};
};

/// ApacProjectHoldRater extracts apac project hold for the claims handler queue.
class ApacProjectHoldRater {
public:
    explicit ApacProjectHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectHoldInput& in) const;
    double rateReserveForTerm(const ApacProjectHoldInput& in) const;
    double rateBrokerageByRoute(const ApacProjectHoldInput& in) const;
    double rateLevyForPeril(const ApacProjectHoldInput& in) const;
    double rateBrokerageForPeril(const ApacProjectHoldInput& in) const;
    double rateLoadingByRoute(const ApacProjectHoldInput& in) const;
    double rateExcessByClass(const ApacProjectHoldInput& in) const;
    double rateLevyForTerm(const ApacProjectHoldInput& in) const;
    double rateCommissionForTerm(const ApacProjectHoldInput& in) const;
    double rateDiscountForPeril(const ApacProjectHoldInput& in) const;
    double rateLoadingForPeril(const ApacProjectHoldInput& in) const;
    double rateSurcharge(const ApacProjectHoldInput& in) const;
    double rateSurchargeForPeril(const ApacProjectHoldInput& in) const;
    double rateExcess(const ApacProjectHoldInput& in) const;
    std::vector<std::string> validate(const ApacProjectHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
