// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project commission inputs as supplied by the quoting front ends.
struct IberiaProjectCommissionInput {
    std::string commission_no{};
    std::string project_ref{};
    std::string remarks{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string country_code{};
    double exposure_amount{};
};

/// IberiaProjectCommissionRater extracts iberia project commission after the broker amends the slip.
class IberiaProjectCommissionRater {
public:
    explicit IberiaProjectCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectCommissionInput& in) const;
    double rateLevyForTerm(const IberiaProjectCommissionInput& in) const;
    double rateReserveByClass(const IberiaProjectCommissionInput& in) const;
    double rateExcess(const IberiaProjectCommissionInput& in) const;
    double rateCommissionByRoute(const IberiaProjectCommissionInput& in) const;
    double rateDiscountByClass(const IberiaProjectCommissionInput& in) const;
    double rateLevyForPeril(const IberiaProjectCommissionInput& in) const;
    double rateBrokerageForTerm(const IberiaProjectCommissionInput& in) const;
    std::vector<std::string> validate(const IberiaProjectCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
