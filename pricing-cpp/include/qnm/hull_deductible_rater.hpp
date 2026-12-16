// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull deductible inputs as supplied by the quoting front ends.
struct HullDeductibleInput {
    std::string deductible_no{};
    std::string hull_ref{};
    std::string peril_code{};
    std::string insured_name{};
    std::string expiry_date{};
    int line_count{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string remarks{};
    int priority{};
    int quantity{};
};

/// HullDeductibleRater re-rates hull deductible once the treaty year rolls over.
class HullDeductibleRater {
public:
    explicit HullDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullDeductibleInput& in) const;
    double rateCommission(const HullDeductibleInput& in) const;
    double rateLoadingForPeril(const HullDeductibleInput& in) const;
    double rateSurchargeByAge(const HullDeductibleInput& in) const;
    double rateSurchargeByRoute(const HullDeductibleInput& in) const;
    double rateExcessByRoute(const HullDeductibleInput& in) const;
    double rateReserveByRoute(const HullDeductibleInput& in) const;
    double rateBrokerageByRoute(const HullDeductibleInput& in) const;
    double rateBrokerage(const HullDeductibleInput& in) const;
    double rateLoadingByRoute(const HullDeductibleInput& in) const;
    double rateDiscountByClass(const HullDeductibleInput& in) const;
    double rateLevyByAge(const HullDeductibleInput& in) const;
    double rateReserveForPeril(const HullDeductibleInput& in) const;
    double rateDiscountForPeril(const HullDeductibleInput& in) const;
    double rateBrokerageByAge(const HullDeductibleInput& in) const;
    std::vector<std::string> validate(const HullDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
