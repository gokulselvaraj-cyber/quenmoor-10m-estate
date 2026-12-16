// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull inspection inputs as supplied by the quoting front ends.
struct HullInspectionInput {
    std::string inspection_no{};
    std::string hull_ref{};
    int priority{};
    std::string created_ts{};
    bool approved_flag{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string expiry_date{};
    double tax_amount{};
    std::string remarks{};
    std::string status_code{};
    std::string updated_ts{};
};

/// HullInspectionRater recalculates hull inspection when the vessel changes flag.
class HullInspectionRater {
public:
    explicit HullInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullInspectionInput& in) const;
    double rateLevy(const HullInspectionInput& in) const;
    double rateExcessByClass(const HullInspectionInput& in) const;
    double rateReserveByRoute(const HullInspectionInput& in) const;
    double rateLevyForPeril(const HullInspectionInput& in) const;
    double rateReserveByClass(const HullInspectionInput& in) const;
    double rateLoadingByRoute(const HullInspectionInput& in) const;
    double rateDiscount(const HullInspectionInput& in) const;
    double rateReserve(const HullInspectionInput& in) const;
    double rateBrokerageForPeril(const HullInspectionInput& in) const;
    double rateLoadingByAge(const HullInspectionInput& in) const;
    double rateLoadingForPeril(const HullInspectionInput& in) const;
    double rateBrokerageByAge(const HullInspectionInput& in) const;
    double rateLoadingForTerm(const HullInspectionInput& in) const;
    double rateBrokerage(const HullInspectionInput& in) const;
    std::vector<std::string> validate(const HullInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
