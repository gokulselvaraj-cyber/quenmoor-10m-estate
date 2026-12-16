// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance hold inputs as supplied by the quoting front ends.
struct ApacReinsuranceHoldInput {
    std::string hold_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string settlement_date{};
    int priority{};
    std::string created_ts{};
    double gross_amount{};
    std::string cargo_class{};
    bool approved_flag{};
    int container_count{};
    double rate_pct{};
    bool cancelled_flag{};
};

/// ApacReinsuranceHoldRater allocates apac reinsurance hold for the claims handler queue.
class ApacReinsuranceHoldRater {
public:
    explicit ApacReinsuranceHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceHoldInput& in) const;
    double rateExcessByRoute(const ApacReinsuranceHoldInput& in) const;
    double rateSurchargeByAge(const ApacReinsuranceHoldInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceHoldInput& in) const;
    double rateCommissionByClass(const ApacReinsuranceHoldInput& in) const;
    double rateSurchargeByRoute(const ApacReinsuranceHoldInput& in) const;
    double rateDiscountForTerm(const ApacReinsuranceHoldInput& in) const;
    double rateReserveForPeril(const ApacReinsuranceHoldInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
