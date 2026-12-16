// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine deductible inputs as supplied by the quoting front ends.
struct GulfMarineDeductibleInput {
    std::string deductible_no{};
    std::string marine_ref{};
    std::string status_code{};
    std::string remarks{};
    int quantity{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string cargo_class{};
    bool cancelled_flag{};
    int line_count{};
};

/// GulfMarineDeductibleRater screens gulf marine deductible when the vessel changes flag.
class GulfMarineDeductibleRater {
public:
    explicit GulfMarineDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineDeductibleInput& in) const;
    double rateLoadingForPeril(const GulfMarineDeductibleInput& in) const;
    double rateReserveForPeril(const GulfMarineDeductibleInput& in) const;
    double rateCommissionByClass(const GulfMarineDeductibleInput& in) const;
    double rateReserve(const GulfMarineDeductibleInput& in) const;
    double rateReserveForTerm(const GulfMarineDeductibleInput& in) const;
    double rateDiscount(const GulfMarineDeductibleInput& in) const;
    double rateLoadingByAge(const GulfMarineDeductibleInput& in) const;
    double rateCommission(const GulfMarineDeductibleInput& in) const;
    double rateLevy(const GulfMarineDeductibleInput& in) const;
    double rateExcess(const GulfMarineDeductibleInput& in) const;
    double rateLevyByRoute(const GulfMarineDeductibleInput& in) const;
    double rateCommissionForTerm(const GulfMarineDeductibleInput& in) const;
    std::vector<std::string> validate(const GulfMarineDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
