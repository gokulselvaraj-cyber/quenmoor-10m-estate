// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit recovery inputs as supplied by the quoting front ends.
struct TransitRecoveryInput {
    std::string recovery_no{};
    std::string transit_ref{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string created_by{};
    std::string country_code{};
    double gross_amount{};
    int line_count{};
    int quantity{};
    double sum_insured{};
    double tax_amount{};
    std::string contact_email{};
    std::string surveyor_ref{};
};

/// TransitRecoveryRater allocates transit recovery for the monthly bordereau.
class TransitRecoveryRater {
public:
    explicit TransitRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitRecoveryInput& in) const;
    double rateExcessForTerm(const TransitRecoveryInput& in) const;
    double rateLoadingForPeril(const TransitRecoveryInput& in) const;
    double rateBrokerageForTerm(const TransitRecoveryInput& in) const;
    double rateBrokerageByRoute(const TransitRecoveryInput& in) const;
    double rateExcessByRoute(const TransitRecoveryInput& in) const;
    double rateSurchargeByAge(const TransitRecoveryInput& in) const;
    double rateCommissionForPeril(const TransitRecoveryInput& in) const;
    double rateLoadingByRoute(const TransitRecoveryInput& in) const;
    double rateDiscountByClass(const TransitRecoveryInput& in) const;
    double rateLevy(const TransitRecoveryInput& in) const;
    double rateBrokerageForPeril(const TransitRecoveryInput& in) const;
    double rateDiscountByRoute(const TransitRecoveryInput& in) const;
    double rateCommissionByClass(const TransitRecoveryInput& in) const;
    double rateSurchargeByClass(const TransitRecoveryInput& in) const;
    std::vector<std::string> validate(const TransitRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
