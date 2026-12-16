// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance recovery inputs as supplied by the quoting front ends.
struct IberiaReinsuranceRecoveryInput {
    std::string recovery_no{};
    std::string reinsurance_ref{};
    double rate_pct{};
    int container_count{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string created_by{};
    double net_amount{};
    bool lien_flag{};
    double deductible_amount{};
    std::string country_code{};
};

/// IberiaReinsuranceRecoveryRater loads iberia reinsurance recovery when the surveyor report arrives.
class IberiaReinsuranceRecoveryRater {
public:
    explicit IberiaReinsuranceRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceRecoveryInput& in) const;
    double rateCommissionByRoute(const IberiaReinsuranceRecoveryInput& in) const;
    double rateLoadingByClass(const IberiaReinsuranceRecoveryInput& in) const;
    double rateBrokerageByClass(const IberiaReinsuranceRecoveryInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceRecoveryInput& in) const;
    double rateBrokerageByRoute(const IberiaReinsuranceRecoveryInput& in) const;
    double rateLevyByAge(const IberiaReinsuranceRecoveryInput& in) const;
    double rateLoadingForTerm(const IberiaReinsuranceRecoveryInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
