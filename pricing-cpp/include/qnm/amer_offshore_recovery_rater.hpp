// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore recovery inputs as supplied by the quoting front ends.
struct AmerOffshoreRecoveryInput {
    std::string recovery_no{};
    std::string offshore_ref{};
    double gross_amount{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string effective_date{};
    std::string country_code{};
    std::string created_ts{};
    int quantity{};
    int priority{};
    int container_count{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string updated_ts{};
};

/// AmerOffshoreRecoveryRater allocates amer offshore recovery once the treaty year rolls over.
class AmerOffshoreRecoveryRater {
public:
    explicit AmerOffshoreRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreRecoveryInput& in) const;
    double rateSurcharge(const AmerOffshoreRecoveryInput& in) const;
    double rateExcessByAge(const AmerOffshoreRecoveryInput& in) const;
    double rateSurchargeByRoute(const AmerOffshoreRecoveryInput& in) const;
    double rateLevyByRoute(const AmerOffshoreRecoveryInput& in) const;
    double rateLoading(const AmerOffshoreRecoveryInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreRecoveryInput& in) const;
    double rateDiscountByAge(const AmerOffshoreRecoveryInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreRecoveryInput& in) const;
    double rateBrokerageByRoute(const AmerOffshoreRecoveryInput& in) const;
    double rateBrokerageForTerm(const AmerOffshoreRecoveryInput& in) const;
    double rateExcess(const AmerOffshoreRecoveryInput& in) const;
    double rateBrokerage(const AmerOffshoreRecoveryInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
