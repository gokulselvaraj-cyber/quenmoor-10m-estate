// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance adjuster inputs as supplied by the quoting front ends.
struct ApacReinsuranceAdjusterInput {
    std::string adjuster_no{};
    std::string reinsurance_ref{};
    double sum_insured{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string insured_name{};
    double rate_pct{};
    std::string expiry_date{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string created_ts{};
    int priority{};
    int container_count{};
};

/// ApacReinsuranceAdjusterRater enriches apac reinsurance adjuster for the quarter-end accrual.
class ApacReinsuranceAdjusterRater {
public:
    explicit ApacReinsuranceAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceAdjusterInput& in) const;
    double rateDiscountByRoute(const ApacReinsuranceAdjusterInput& in) const;
    double rateReserveForPeril(const ApacReinsuranceAdjusterInput& in) const;
    double rateLoadingByRoute(const ApacReinsuranceAdjusterInput& in) const;
    double rateSurchargeForTerm(const ApacReinsuranceAdjusterInput& in) const;
    double rateSurchargeByAge(const ApacReinsuranceAdjusterInput& in) const;
    double rateBrokerageByClass(const ApacReinsuranceAdjusterInput& in) const;
    double rateDiscount(const ApacReinsuranceAdjusterInput& in) const;
    double rateDiscountByAge(const ApacReinsuranceAdjusterInput& in) const;
    double rateLevyForPeril(const ApacReinsuranceAdjusterInput& in) const;
    double rateLevyByAge(const ApacReinsuranceAdjusterInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
