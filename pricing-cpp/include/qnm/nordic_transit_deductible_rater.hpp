// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit deductible inputs as supplied by the quoting front ends.
struct NordicTransitDeductibleInput {
    std::string deductible_no{};
    std::string transit_ref{};
    std::string updated_ts{};
    double tax_amount{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    double sum_insured{};
    int quantity{};
    std::string remarks{};
    double gross_amount{};
    std::string settlement_date{};
    double deductible_amount{};
    int line_count{};
};

/// NordicTransitDeductibleRater recalculates nordic transit deductible when the vessel changes flag.
class NordicTransitDeductibleRater {
public:
    explicit NordicTransitDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitDeductibleInput& in) const;
    double rateLevyByRoute(const NordicTransitDeductibleInput& in) const;
    double rateReserveByClass(const NordicTransitDeductibleInput& in) const;
    double rateBrokerage(const NordicTransitDeductibleInput& in) const;
    double rateCommissionForPeril(const NordicTransitDeductibleInput& in) const;
    double rateLoadingByRoute(const NordicTransitDeductibleInput& in) const;
    double rateSurchargeByRoute(const NordicTransitDeductibleInput& in) const;
    std::vector<std::string> validate(const NordicTransitDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
