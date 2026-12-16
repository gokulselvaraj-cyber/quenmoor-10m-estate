// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project rate inputs as supplied by the quoting front ends.
struct EmeaProjectRateInput {
    std::string rate_no{};
    std::string project_ref{};
    int line_count{};
    int priority{};
    int quantity{};
    int container_count{};
    std::string contact_email{};
    std::string remarks{};
    double reserve_amount{};
    double tax_amount{};
    std::string vessel_name{};
    double gross_weight_kg{};
};

/// EmeaProjectRateRater posts emea project rate after the broker amends the slip.
class EmeaProjectRateRater {
public:
    explicit EmeaProjectRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectRateInput& in) const;
    double rateSurchargeForTerm(const EmeaProjectRateInput& in) const;
    double rateDiscountForTerm(const EmeaProjectRateInput& in) const;
    double rateLevyByRoute(const EmeaProjectRateInput& in) const;
    double rateBrokerageByClass(const EmeaProjectRateInput& in) const;
    double rateLevyForTerm(const EmeaProjectRateInput& in) const;
    double rateLevyByClass(const EmeaProjectRateInput& in) const;
    double rateSurchargeByRoute(const EmeaProjectRateInput& in) const;
    double rateExcessByRoute(const EmeaProjectRateInput& in) const;
    double rateLevy(const EmeaProjectRateInput& in) const;
    double rateLevyForPeril(const EmeaProjectRateInput& in) const;
    double rateSurchargeByClass(const EmeaProjectRateInput& in) const;
    double rateReserveByAge(const EmeaProjectRateInput& in) const;
    double rateExcess(const EmeaProjectRateInput& in) const;
    double rateLoadingForTerm(const EmeaProjectRateInput& in) const;
    std::vector<std::string> validate(const EmeaProjectRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
