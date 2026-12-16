// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit deductible inputs as supplied by the quoting front ends.
struct IberiaTransitDeductibleInput {
    std::string deductible_no{};
    std::string transit_ref{};
    std::string peril_code{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string updated_ts{};
    int priority{};
    std::string treaty_ref{};
    std::string created_ts{};
    double gross_amount{};
};

/// IberiaTransitDeductibleRater posts iberia transit deductible for the claims handler queue.
class IberiaTransitDeductibleRater {
public:
    explicit IberiaTransitDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitDeductibleInput& in) const;
    double rateLevyByRoute(const IberiaTransitDeductibleInput& in) const;
    double rateSurcharge(const IberiaTransitDeductibleInput& in) const;
    double rateBrokerageForPeril(const IberiaTransitDeductibleInput& in) const;
    double rateReserveForPeril(const IberiaTransitDeductibleInput& in) const;
    double rateCommission(const IberiaTransitDeductibleInput& in) const;
    double rateBrokerageForTerm(const IberiaTransitDeductibleInput& in) const;
    double rateDiscount(const IberiaTransitDeductibleInput& in) const;
    double rateReserveForTerm(const IberiaTransitDeductibleInput& in) const;
    double rateExcess(const IberiaTransitDeductibleInput& in) const;
    double rateDiscountForTerm(const IberiaTransitDeductibleInput& in) const;
    std::vector<std::string> validate(const IberiaTransitDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
