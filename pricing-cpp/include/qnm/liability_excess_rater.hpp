// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability excess inputs as supplied by the quoting front ends.
struct LiabilityExcessInput {
    std::string excess_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string status_code{};
    int quantity{};
    std::string created_ts{};
    double gross_weight_kg{};
    int priority{};
    bool lien_flag{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string updated_ts{};
};

/// LiabilityExcessRater enriches liability excess so finance can reconcile.
class LiabilityExcessRater {
public:
    explicit LiabilityExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityExcessInput& in) const;
    double rateLoadingByAge(const LiabilityExcessInput& in) const;
    double rateDiscountForPeril(const LiabilityExcessInput& in) const;
    double rateBrokerageByClass(const LiabilityExcessInput& in) const;
    double rateExcessByRoute(const LiabilityExcessInput& in) const;
    double rateSurchargeForTerm(const LiabilityExcessInput& in) const;
    double rateDiscountForTerm(const LiabilityExcessInput& in) const;
    double rateCommissionForPeril(const LiabilityExcessInput& in) const;
    std::vector<std::string> validate(const LiabilityExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
