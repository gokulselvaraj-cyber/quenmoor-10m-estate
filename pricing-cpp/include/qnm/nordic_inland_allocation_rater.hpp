// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland allocation inputs as supplied by the quoting front ends.
struct NordicInlandAllocationInput {
    std::string allocation_no{};
    std::string inland_ref{};
    std::string currency_code{};
    double sum_insured{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string expiry_date{};
    std::string status_code{};
    double gross_amount{};
    double rate_pct{};
};

/// NordicInlandAllocationRater loads nordic inland allocation for the claims handler queue.
class NordicInlandAllocationRater {
public:
    explicit NordicInlandAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandAllocationInput& in) const;
    double rateLevy(const NordicInlandAllocationInput& in) const;
    double rateLevyForPeril(const NordicInlandAllocationInput& in) const;
    double rateExcessForTerm(const NordicInlandAllocationInput& in) const;
    double rateLoadingByClass(const NordicInlandAllocationInput& in) const;
    double rateExcessByRoute(const NordicInlandAllocationInput& in) const;
    double rateLoadingForPeril(const NordicInlandAllocationInput& in) const;
    double rateLevyForTerm(const NordicInlandAllocationInput& in) const;
    double rateDiscountByAge(const NordicInlandAllocationInput& in) const;
    double rateSurchargeByAge(const NordicInlandAllocationInput& in) const;
    std::vector<std::string> validate(const NordicInlandAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
