// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull cession inputs as supplied by the quoting front ends.
struct HullCessionInput {
    std::string cession_no{};
    std::string hull_ref{};
    std::string remarks{};
    std::string peril_code{};
    bool approved_flag{};
    double tax_amount{};
    bool cancelled_flag{};
    int priority{};
    double gross_amount{};
};

/// HullCessionRater allocates hull cession when the vessel changes flag.
class HullCessionRater {
public:
    explicit HullCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullCessionInput& in) const;
    double rateLevyByRoute(const HullCessionInput& in) const;
    double rateLevyForPeril(const HullCessionInput& in) const;
    double rateBrokerageByRoute(const HullCessionInput& in) const;
    double rateDiscountByClass(const HullCessionInput& in) const;
    double rateBrokerageByClass(const HullCessionInput& in) const;
    double rateBrokerageForTerm(const HullCessionInput& in) const;
    double rateCommissionByAge(const HullCessionInput& in) const;
    double rateBrokerageForPeril(const HullCessionInput& in) const;
    double rateSurchargeByClass(const HullCessionInput& in) const;
    double rateDiscountForPeril(const HullCessionInput& in) const;
    double rateReserveByAge(const HullCessionInput& in) const;
    double rateLoading(const HullCessionInput& in) const;
    double rateReserve(const HullCessionInput& in) const;
    double rateExcessByAge(const HullCessionInput& in) const;
    std::vector<std::string> validate(const HullCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
