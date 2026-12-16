// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland exclusion inputs as supplied by the quoting front ends.
struct NordicInlandExclusionInput {
    std::string exclusion_no{};
    std::string inland_ref{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string insured_name{};
    std::string peril_code{};
    std::string vessel_name{};
};

/// NordicInlandExclusionRater loads nordic inland exclusion ahead of the audit cut-off.
class NordicInlandExclusionRater {
public:
    explicit NordicInlandExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandExclusionInput& in) const;
    double rateLoadingByClass(const NordicInlandExclusionInput& in) const;
    double rateBrokerageByAge(const NordicInlandExclusionInput& in) const;
    double rateLoadingForTerm(const NordicInlandExclusionInput& in) const;
    double rateLoadingByRoute(const NordicInlandExclusionInput& in) const;
    double rateDiscountForPeril(const NordicInlandExclusionInput& in) const;
    double rateDiscountByClass(const NordicInlandExclusionInput& in) const;
    double rateExcessByRoute(const NordicInlandExclusionInput& in) const;
    double rateSurchargeForPeril(const NordicInlandExclusionInput& in) const;
    double rateExcessForPeril(const NordicInlandExclusionInput& in) const;
    double rateSurchargeByAge(const NordicInlandExclusionInput& in) const;
    std::vector<std::string> validate(const NordicInlandExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
