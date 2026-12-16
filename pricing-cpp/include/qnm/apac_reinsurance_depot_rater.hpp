// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance depot inputs as supplied by the quoting front ends.
struct ApacReinsuranceDepotInput {
    std::string depot_no{};
    std::string reinsurance_ref{};
    int container_count{};
    std::string country_code{};
    std::string currency_code{};
    std::string status_code{};
    double rate_pct{};
    double gross_amount{};
    int priority{};
};

/// ApacReinsuranceDepotRater validates apac reinsurance depot for the quarter-end accrual.
class ApacReinsuranceDepotRater {
public:
    explicit ApacReinsuranceDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceDepotInput& in) const;
    double rateBrokerage(const ApacReinsuranceDepotInput& in) const;
    double rateLoadingForPeril(const ApacReinsuranceDepotInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceDepotInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceDepotInput& in) const;
    double rateCommissionByClass(const ApacReinsuranceDepotInput& in) const;
    double rateDiscountByAge(const ApacReinsuranceDepotInput& in) const;
    double rateSurchargeForTerm(const ApacReinsuranceDepotInput& in) const;
    double rateSurchargeByRoute(const ApacReinsuranceDepotInput& in) const;
    double rateLevy(const ApacReinsuranceDepotInput& in) const;
    double rateCommissionByRoute(const ApacReinsuranceDepotInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
