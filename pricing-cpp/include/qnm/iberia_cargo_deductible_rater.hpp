// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo deductible inputs as supplied by the quoting front ends.
struct IberiaCargoDeductibleInput {
    std::string deductible_no{};
    std::string cargo_ref{};
    int quantity{};
    std::string created_by{};
    double tax_amount{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
};

/// IberiaCargoDeductibleRater posts iberia cargo deductible for the nightly close.
class IberiaCargoDeductibleRater {
public:
    explicit IberiaCargoDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoDeductibleInput& in) const;
    double rateCommissionByRoute(const IberiaCargoDeductibleInput& in) const;
    double rateBrokerageByAge(const IberiaCargoDeductibleInput& in) const;
    double rateCommissionForTerm(const IberiaCargoDeductibleInput& in) const;
    double rateLevyByClass(const IberiaCargoDeductibleInput& in) const;
    double rateReserveForTerm(const IberiaCargoDeductibleInput& in) const;
    double rateExcessByRoute(const IberiaCargoDeductibleInput& in) const;
    double rateLevyForTerm(const IberiaCargoDeductibleInput& in) const;
    double rateBrokerageByRoute(const IberiaCargoDeductibleInput& in) const;
    double rateCommissionByClass(const IberiaCargoDeductibleInput& in) const;
    double rateDiscountForTerm(const IberiaCargoDeductibleInput& in) const;
    double rateExcessForTerm(const IberiaCargoDeductibleInput& in) const;
    std::vector<std::string> validate(const IberiaCargoDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
