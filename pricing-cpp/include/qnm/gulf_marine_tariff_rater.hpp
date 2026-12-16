// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine tariff inputs as supplied by the quoting front ends.
struct GulfMarineTariffInput {
    std::string tariff_no{};
    std::string marine_ref{};
    std::string vessel_name{};
    std::string created_by{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string settlement_date{};
    std::string treaty_ref{};
    int line_count{};
    double reserve_amount{};
    double gross_amount{};
    double tax_amount{};
    double deductible_amount{};
};

/// GulfMarineTariffRater screens gulf marine tariff for the nightly close.
class GulfMarineTariffRater {
public:
    explicit GulfMarineTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineTariffInput& in) const;
    double rateLevyByClass(const GulfMarineTariffInput& in) const;
    double rateBrokerageByAge(const GulfMarineTariffInput& in) const;
    double rateExcessForTerm(const GulfMarineTariffInput& in) const;
    double rateCommissionByClass(const GulfMarineTariffInput& in) const;
    double rateExcess(const GulfMarineTariffInput& in) const;
    double rateLoadingForTerm(const GulfMarineTariffInput& in) const;
    double rateBrokerageByClass(const GulfMarineTariffInput& in) const;
    double rateReserveForTerm(const GulfMarineTariffInput& in) const;
    double rateDiscount(const GulfMarineTariffInput& in) const;
    std::vector<std::string> validate(const GulfMarineTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
