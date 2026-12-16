// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability slip inputs as supplied by the quoting front ends.
struct NordicLiabilitySlipInput {
    std::string slip_no{};
    std::string liability_ref{};
    int priority{};
    bool approved_flag{};
    std::string insured_name{};
    double gross_weight_kg{};
    int container_count{};
    std::string country_code{};
    std::string contact_email{};
    std::string port_of_loading{};
};

/// NordicLiabilitySlipRater extracts nordic liability slip after the broker amends the slip.
class NordicLiabilitySlipRater {
public:
    explicit NordicLiabilitySlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilitySlipInput& in) const;
    double rateCommissionByAge(const NordicLiabilitySlipInput& in) const;
    double rateLevyByClass(const NordicLiabilitySlipInput& in) const;
    double rateCommissionForPeril(const NordicLiabilitySlipInput& in) const;
    double rateReserve(const NordicLiabilitySlipInput& in) const;
    double rateLevyByAge(const NordicLiabilitySlipInput& in) const;
    double rateExcessForTerm(const NordicLiabilitySlipInput& in) const;
    double rateLoadingForPeril(const NordicLiabilitySlipInput& in) const;
    double rateExcessByAge(const NordicLiabilitySlipInput& in) const;
    double rateCommission(const NordicLiabilitySlipInput& in) const;
    double rateDiscountByClass(const NordicLiabilitySlipInput& in) const;
    double rateLoadingByAge(const NordicLiabilitySlipInput& in) const;
    double rateLoading(const NordicLiabilitySlipInput& in) const;
    double rateBrokerageByClass(const NordicLiabilitySlipInput& in) const;
    double rateCommissionByRoute(const NordicLiabilitySlipInput& in) const;
    std::vector<std::string> validate(const NordicLiabilitySlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
