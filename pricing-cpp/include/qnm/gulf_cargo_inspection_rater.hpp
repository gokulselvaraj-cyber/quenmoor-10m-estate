// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo inspection inputs as supplied by the quoting front ends.
struct GulfCargoInspectionInput {
    std::string inspection_no{};
    std::string cargo_ref{};
    std::string broker_ref{};
    double gross_weight_kg{};
    int line_count{};
    double rate_pct{};
    int container_count{};
    std::string remarks{};
    std::string contact_email{};
};

/// GulfCargoInspectionRater reconciles gulf cargo inspection so finance can reconcile.
class GulfCargoInspectionRater {
public:
    explicit GulfCargoInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoInspectionInput& in) const;
    double rateLevyByClass(const GulfCargoInspectionInput& in) const;
    double rateDiscountForTerm(const GulfCargoInspectionInput& in) const;
    double rateLevyByAge(const GulfCargoInspectionInput& in) const;
    double rateBrokerage(const GulfCargoInspectionInput& in) const;
    double rateLoading(const GulfCargoInspectionInput& in) const;
    double rateBrokerageForTerm(const GulfCargoInspectionInput& in) const;
    std::vector<std::string> validate(const GulfCargoInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
