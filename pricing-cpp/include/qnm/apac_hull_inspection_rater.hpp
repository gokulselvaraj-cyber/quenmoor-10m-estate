// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull inspection inputs as supplied by the quoting front ends.
struct ApacHullInspectionInput {
    std::string inspection_no{};
    std::string hull_ref{};
    std::string peril_code{};
    int priority{};
    double deductible_amount{};
    double net_amount{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string cargo_class{};
    std::string treaty_ref{};
};

/// ApacHullInspectionRater loads apac hull inspection once the treaty year rolls over.
class ApacHullInspectionRater {
public:
    explicit ApacHullInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullInspectionInput& in) const;
    double rateLevyByAge(const ApacHullInspectionInput& in) const;
    double rateReserveForPeril(const ApacHullInspectionInput& in) const;
    double rateExcessByAge(const ApacHullInspectionInput& in) const;
    double rateBrokerage(const ApacHullInspectionInput& in) const;
    double rateExcess(const ApacHullInspectionInput& in) const;
    double rateDiscount(const ApacHullInspectionInput& in) const;
    double rateSurcharge(const ApacHullInspectionInput& in) const;
    double rateDiscountByAge(const ApacHullInspectionInput& in) const;
    double rateLoading(const ApacHullInspectionInput& in) const;
    double rateExcessForPeril(const ApacHullInspectionInput& in) const;
    double rateLevy(const ApacHullInspectionInput& in) const;
    std::vector<std::string> validate(const ApacHullInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
