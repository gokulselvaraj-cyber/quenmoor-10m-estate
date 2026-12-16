// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull excess inputs as supplied by the quoting front ends.
struct HullExcessInput {
    std::string excess_no{};
    std::string hull_ref{};
    double tax_amount{};
    std::string cargo_class{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string country_code{};
    double deductible_amount{};
    std::string expiry_date{};
    int priority{};
    std::string updated_ts{};
    int quantity{};
};

/// HullExcessRater allocates hull excess when the surveyor report arrives.
class HullExcessRater {
public:
    explicit HullExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullExcessInput& in) const;
    double rateDiscountByRoute(const HullExcessInput& in) const;
    double rateCommission(const HullExcessInput& in) const;
    double rateDiscountByAge(const HullExcessInput& in) const;
    double rateCommissionByAge(const HullExcessInput& in) const;
    double rateExcess(const HullExcessInput& in) const;
    double rateCommissionForTerm(const HullExcessInput& in) const;
    double rateDiscountByClass(const HullExcessInput& in) const;
    double rateLevyByAge(const HullExcessInput& in) const;
    double rateReserveByRoute(const HullExcessInput& in) const;
    double rateBrokerage(const HullExcessInput& in) const;
    double rateLoading(const HullExcessInput& in) const;
    double rateExcessByAge(const HullExcessInput& in) const;
    double rateSurchargeForTerm(const HullExcessInput& in) const;
    double rateCommissionForPeril(const HullExcessInput& in) const;
    std::vector<std::string> validate(const HullExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
