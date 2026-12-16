// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project commission inputs as supplied by the quoting front ends.
struct AmerProjectCommissionInput {
    std::string commission_no{};
    std::string project_ref{};
    double net_amount{};
    std::string updated_ts{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    int container_count{};
    std::string currency_code{};
    std::string peril_code{};
    std::string country_code{};
};

/// AmerProjectCommissionRater extracts amer project commission for the monthly bordereau.
class AmerProjectCommissionRater {
public:
    explicit AmerProjectCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectCommissionInput& in) const;
    double rateDiscount(const AmerProjectCommissionInput& in) const;
    double rateCommission(const AmerProjectCommissionInput& in) const;
    double rateLevyForTerm(const AmerProjectCommissionInput& in) const;
    double rateBrokerageByClass(const AmerProjectCommissionInput& in) const;
    double rateLoadingForPeril(const AmerProjectCommissionInput& in) const;
    double rateDiscountByRoute(const AmerProjectCommissionInput& in) const;
    std::vector<std::string> validate(const AmerProjectCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
