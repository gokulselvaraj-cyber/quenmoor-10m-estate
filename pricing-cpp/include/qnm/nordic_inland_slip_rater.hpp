// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland slip inputs as supplied by the quoting front ends.
struct NordicInlandSlipInput {
    std::string slip_no{};
    std::string inland_ref{};
    std::string voyage_ref{};
    std::string country_code{};
    int line_count{};
    std::string insured_name{};
    std::string created_by{};
    std::string updated_ts{};
    double deductible_amount{};
    double tax_amount{};
    std::string cargo_class{};
    std::string status_code{};
    int quantity{};
};

/// NordicInlandSlipRater screens nordic inland slip once the treaty year rolls over.
class NordicInlandSlipRater {
public:
    explicit NordicInlandSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandSlipInput& in) const;
    double rateReserveByClass(const NordicInlandSlipInput& in) const;
    double rateReserveByAge(const NordicInlandSlipInput& in) const;
    double rateExcess(const NordicInlandSlipInput& in) const;
    double rateReserveByRoute(const NordicInlandSlipInput& in) const;
    double rateCommissionForPeril(const NordicInlandSlipInput& in) const;
    double rateReserveForPeril(const NordicInlandSlipInput& in) const;
    double rateSurchargeForPeril(const NordicInlandSlipInput& in) const;
    double rateCommission(const NordicInlandSlipInput& in) const;
    double rateExcessByAge(const NordicInlandSlipInput& in) const;
    double rateCommissionByClass(const NordicInlandSlipInput& in) const;
    double rateLevyByAge(const NordicInlandSlipInput& in) const;
    double rateSurcharge(const NordicInlandSlipInput& in) const;
    std::vector<std::string> validate(const NordicInlandSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
