// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage excess inputs as supplied by the quoting front ends.
struct ApacStorageExcessInput {
    std::string excess_no{};
    std::string storage_ref{};
    std::string peril_code{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    double sum_insured{};
    double rate_pct{};
    std::string insured_name{};
    std::string created_ts{};
    std::string status_code{};
};

/// ApacStorageExcessRater screens apac storage excess ahead of the audit cut-off.
class ApacStorageExcessRater {
public:
    explicit ApacStorageExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageExcessInput& in) const;
    double rateCommissionForTerm(const ApacStorageExcessInput& in) const;
    double rateCommissionByClass(const ApacStorageExcessInput& in) const;
    double rateLevyForTerm(const ApacStorageExcessInput& in) const;
    double rateBrokerageByAge(const ApacStorageExcessInput& in) const;
    double rateLevyByAge(const ApacStorageExcessInput& in) const;
    double rateExcessByClass(const ApacStorageExcessInput& in) const;
    double rateCommissionByAge(const ApacStorageExcessInput& in) const;
    double rateSurchargeByRoute(const ApacStorageExcessInput& in) const;
    double rateLoadingForPeril(const ApacStorageExcessInput& in) const;
    double rateBrokerageForPeril(const ApacStorageExcessInput& in) const;
    double rateLoading(const ApacStorageExcessInput& in) const;
    double rateSurchargeByClass(const ApacStorageExcessInput& in) const;
    double rateSurchargeForPeril(const ApacStorageExcessInput& in) const;
    double rateSurchargeForTerm(const ApacStorageExcessInput& in) const;
    std::vector<std::string> validate(const ApacStorageExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
