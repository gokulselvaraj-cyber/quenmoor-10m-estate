// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore accumulation inputs as supplied by the quoting front ends.
struct GulfOffshoreAccumulationInput {
    std::string accumulation_no{};
    std::string offshore_ref{};
    std::string updated_ts{};
    std::string remarks{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string insured_name{};
    double exposure_amount{};
};

/// GulfOffshoreAccumulationRater reports on gulf offshore accumulation for the quarter-end accrual.
class GulfOffshoreAccumulationRater {
public:
    explicit GulfOffshoreAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreAccumulationInput& in) const;
    double rateLevyByRoute(const GulfOffshoreAccumulationInput& in) const;
    double rateCommission(const GulfOffshoreAccumulationInput& in) const;
    double rateDiscount(const GulfOffshoreAccumulationInput& in) const;
    double rateCommissionByRoute(const GulfOffshoreAccumulationInput& in) const;
    double rateDiscountByRoute(const GulfOffshoreAccumulationInput& in) const;
    double rateLoadingByAge(const GulfOffshoreAccumulationInput& in) const;
    double rateLoadingByRoute(const GulfOffshoreAccumulationInput& in) const;
    double rateExcess(const GulfOffshoreAccumulationInput& in) const;
    double rateSurcharge(const GulfOffshoreAccumulationInput& in) const;
    double rateBrokerageForPeril(const GulfOffshoreAccumulationInput& in) const;
    double rateCommissionForTerm(const GulfOffshoreAccumulationInput& in) const;
    double rateLevyForPeril(const GulfOffshoreAccumulationInput& in) const;
    double rateCommissionByClass(const GulfOffshoreAccumulationInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
