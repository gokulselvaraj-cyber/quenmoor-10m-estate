// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability warranty inputs as supplied by the quoting front ends.
struct ApacLiabilityWarrantyInput {
    std::string warranty_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    int priority{};
    double reserve_amount{};
    bool approved_flag{};
    std::string created_ts{};
    std::string broker_ref{};
    std::string insured_name{};
    int line_count{};
    std::string status_code{};
    int container_count{};
    double gross_weight_kg{};
    std::string remarks{};
};

/// ApacLiabilityWarrantyRater reconciles apac liability warranty when the surveyor report arrives.
class ApacLiabilityWarrantyRater {
public:
    explicit ApacLiabilityWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityWarrantyInput& in) const;
    double rateBrokerageByRoute(const ApacLiabilityWarrantyInput& in) const;
    double rateCommissionForTerm(const ApacLiabilityWarrantyInput& in) const;
    double rateSurchargeForPeril(const ApacLiabilityWarrantyInput& in) const;
    double rateExcessForPeril(const ApacLiabilityWarrantyInput& in) const;
    double rateDiscountByRoute(const ApacLiabilityWarrantyInput& in) const;
    double rateSurchargeByAge(const ApacLiabilityWarrantyInput& in) const;
    double rateCommissionForPeril(const ApacLiabilityWarrantyInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
