// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull recovery inputs as supplied by the quoting front ends.
struct ApacHullRecoveryInput {
    std::string recovery_no{};
    std::string hull_ref{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string updated_ts{};
    double tax_amount{};
    std::string effective_date{};
    int priority{};
    std::string expiry_date{};
    std::string created_by{};
    std::string status_code{};
};

/// ApacHullRecoveryRater reconciles apac hull recovery for the monthly bordereau.
class ApacHullRecoveryRater {
public:
    explicit ApacHullRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullRecoveryInput& in) const;
    double rateExcessByClass(const ApacHullRecoveryInput& in) const;
    double rateReserve(const ApacHullRecoveryInput& in) const;
    double rateCommissionForPeril(const ApacHullRecoveryInput& in) const;
    double rateLoadingByRoute(const ApacHullRecoveryInput& in) const;
    double rateLoading(const ApacHullRecoveryInput& in) const;
    double rateReserveByRoute(const ApacHullRecoveryInput& in) const;
    double rateExcess(const ApacHullRecoveryInput& in) const;
    double rateReserveByClass(const ApacHullRecoveryInput& in) const;
    double rateCommissionByAge(const ApacHullRecoveryInput& in) const;
    std::vector<std::string> validate(const ApacHullRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
