// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance lineslip inputs as supplied by the quoting front ends.
struct ApacReinsuranceLineslipInput {
    std::string lineslip_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    std::string settlement_date{};
    int container_count{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string port_of_loading{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string peril_code{};
    double reserve_amount{};
    std::string created_ts{};
    double deductible_amount{};
};

/// ApacReinsuranceLineslipRater reverses apac reinsurance lineslip ahead of the audit cut-off.
class ApacReinsuranceLineslipRater {
public:
    explicit ApacReinsuranceLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceLineslipInput& in) const;
    double rateSurchargeForTerm(const ApacReinsuranceLineslipInput& in) const;
    double rateCommissionByRoute(const ApacReinsuranceLineslipInput& in) const;
    double rateBrokerageForPeril(const ApacReinsuranceLineslipInput& in) const;
    double rateBrokerageForTerm(const ApacReinsuranceLineslipInput& in) const;
    double rateExcessForTerm(const ApacReinsuranceLineslipInput& in) const;
    double rateExcessByRoute(const ApacReinsuranceLineslipInput& in) const;
    double rateCommissionByAge(const ApacReinsuranceLineslipInput& in) const;
    double rateCommission(const ApacReinsuranceLineslipInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
