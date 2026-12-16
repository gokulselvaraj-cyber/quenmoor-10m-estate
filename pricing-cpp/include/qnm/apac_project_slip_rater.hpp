// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project slip inputs as supplied by the quoting front ends.
struct ApacProjectSlipInput {
    std::string slip_no{};
    std::string project_ref{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string vessel_name{};
    int container_count{};
    double rate_pct{};
    int line_count{};
    std::string cargo_class{};
    std::string updated_ts{};
    std::string insured_name{};
    std::string treaty_ref{};
    bool approved_flag{};
};

/// ApacProjectSlipRater allocates apac project slip once the treaty year rolls over.
class ApacProjectSlipRater {
public:
    explicit ApacProjectSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectSlipInput& in) const;
    double rateBrokerageForPeril(const ApacProjectSlipInput& in) const;
    double rateBrokerage(const ApacProjectSlipInput& in) const;
    double rateReserveByClass(const ApacProjectSlipInput& in) const;
    double rateDiscountForPeril(const ApacProjectSlipInput& in) const;
    double rateLevyForPeril(const ApacProjectSlipInput& in) const;
    double rateCommissionForTerm(const ApacProjectSlipInput& in) const;
    double rateCommission(const ApacProjectSlipInput& in) const;
    double rateLevy(const ApacProjectSlipInput& in) const;
    double rateLoading(const ApacProjectSlipInput& in) const;
    double rateExcessByRoute(const ApacProjectSlipInput& in) const;
    double rateExcessForPeril(const ApacProjectSlipInput& in) const;
    double rateSurchargeByRoute(const ApacProjectSlipInput& in) const;
    double rateSurchargeForPeril(const ApacProjectSlipInput& in) const;
    std::vector<std::string> validate(const ApacProjectSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
