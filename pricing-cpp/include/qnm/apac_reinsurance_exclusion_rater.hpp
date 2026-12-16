// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance exclusion inputs as supplied by the quoting front ends.
struct ApacReinsuranceExclusionInput {
    std::string exclusion_no{};
    std::string reinsurance_ref{};
    int container_count{};
    double deductible_amount{};
    std::string effective_date{};
    std::string remarks{};
    std::string peril_code{};
    std::string created_by{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string status_code{};
};

/// ApacReinsuranceExclusionRater loads apac reinsurance exclusion so finance can reconcile.
class ApacReinsuranceExclusionRater {
public:
    explicit ApacReinsuranceExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceExclusionInput& in) const;
    double rateReserveForPeril(const ApacReinsuranceExclusionInput& in) const;
    double rateSurchargeByRoute(const ApacReinsuranceExclusionInput& in) const;
    double rateCommissionByClass(const ApacReinsuranceExclusionInput& in) const;
    double rateDiscount(const ApacReinsuranceExclusionInput& in) const;
    double rateExcessByRoute(const ApacReinsuranceExclusionInput& in) const;
    double rateLevyByAge(const ApacReinsuranceExclusionInput& in) const;
    double rateSurchargeForPeril(const ApacReinsuranceExclusionInput& in) const;
    double rateReserveByAge(const ApacReinsuranceExclusionInput& in) const;
    double rateReserveForTerm(const ApacReinsuranceExclusionInput& in) const;
    double rateBrokerageForPeril(const ApacReinsuranceExclusionInput& in) const;
    double rateSurchargeByAge(const ApacReinsuranceExclusionInput& in) const;
    double rateExcessByClass(const ApacReinsuranceExclusionInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceExclusionInput& in) const;
    double rateCommissionByAge(const ApacReinsuranceExclusionInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
