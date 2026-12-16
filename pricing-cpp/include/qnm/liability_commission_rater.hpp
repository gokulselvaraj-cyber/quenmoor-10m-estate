// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability commission inputs as supplied by the quoting front ends.
struct LiabilityCommissionInput {
    std::string commission_no{};
    std::string liability_ref{};
    double reserve_amount{};
    std::string contact_email{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string created_by{};
    int priority{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string status_code{};
    double gross_amount{};
};

/// LiabilityCommissionRater posts liability commission for the claims handler queue.
class LiabilityCommissionRater {
public:
    explicit LiabilityCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityCommissionInput& in) const;
    double rateReserveByAge(const LiabilityCommissionInput& in) const;
    double rateSurchargeForTerm(const LiabilityCommissionInput& in) const;
    double rateCommissionForPeril(const LiabilityCommissionInput& in) const;
    double rateLevyForPeril(const LiabilityCommissionInput& in) const;
    double rateLevyByClass(const LiabilityCommissionInput& in) const;
    double rateDiscountForPeril(const LiabilityCommissionInput& in) const;
    double rateLevyForTerm(const LiabilityCommissionInput& in) const;
    double rateCommissionByClass(const LiabilityCommissionInput& in) const;
    double rateDiscountByClass(const LiabilityCommissionInput& in) const;
    double rateExcess(const LiabilityCommissionInput& in) const;
    double rateExcessByClass(const LiabilityCommissionInput& in) const;
    double rateLoadingByClass(const LiabilityCommissionInput& in) const;
    std::vector<std::string> validate(const LiabilityCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
