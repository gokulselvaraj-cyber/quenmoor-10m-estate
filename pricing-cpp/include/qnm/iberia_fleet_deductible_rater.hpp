// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet deductible inputs as supplied by the quoting front ends.
struct IberiaFleetDeductibleInput {
    std::string deductible_no{};
    std::string fleet_ref{};
    double rate_pct{};
    double gross_amount{};
    std::string broker_ref{};
    bool approved_flag{};
    int container_count{};
    double gross_weight_kg{};
    std::string cargo_class{};
    int line_count{};
};

/// IberiaFleetDeductibleRater extracts iberia fleet deductible when the vessel changes flag.
class IberiaFleetDeductibleRater {
public:
    explicit IberiaFleetDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetDeductibleInput& in) const;
    double rateLevyByClass(const IberiaFleetDeductibleInput& in) const;
    double rateDiscount(const IberiaFleetDeductibleInput& in) const;
    double rateLevyForPeril(const IberiaFleetDeductibleInput& in) const;
    double rateLoadingForPeril(const IberiaFleetDeductibleInput& in) const;
    double rateLoadingForTerm(const IberiaFleetDeductibleInput& in) const;
    double rateReserveForTerm(const IberiaFleetDeductibleInput& in) const;
    double rateReserveByAge(const IberiaFleetDeductibleInput& in) const;
    double rateSurchargeByAge(const IberiaFleetDeductibleInput& in) const;
    double rateExcessForTerm(const IberiaFleetDeductibleInput& in) const;
    std::vector<std::string> validate(const IberiaFleetDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
