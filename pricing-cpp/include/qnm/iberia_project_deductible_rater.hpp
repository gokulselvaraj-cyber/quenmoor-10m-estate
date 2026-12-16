// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project deductible inputs as supplied by the quoting front ends.
struct IberiaProjectDeductibleInput {
    std::string deductible_no{};
    std::string project_ref{};
    std::string currency_code{};
    std::string created_by{};
    std::string updated_ts{};
    std::string country_code{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string status_code{};
    int quantity{};
    std::string surveyor_ref{};
};

/// IberiaProjectDeductibleRater reconciles iberia project deductible when the vessel changes flag.
class IberiaProjectDeductibleRater {
public:
    explicit IberiaProjectDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectDeductibleInput& in) const;
    double rateDiscountForPeril(const IberiaProjectDeductibleInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectDeductibleInput& in) const;
    double rateExcessForTerm(const IberiaProjectDeductibleInput& in) const;
    double rateExcessByRoute(const IberiaProjectDeductibleInput& in) const;
    double rateLevyForTerm(const IberiaProjectDeductibleInput& in) const;
    double rateDiscountByRoute(const IberiaProjectDeductibleInput& in) const;
    std::vector<std::string> validate(const IberiaProjectDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
