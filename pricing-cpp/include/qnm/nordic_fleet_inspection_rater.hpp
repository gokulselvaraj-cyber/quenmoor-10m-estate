// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet inspection inputs as supplied by the quoting front ends.
struct NordicFleetInspectionInput {
    std::string inspection_no{};
    std::string fleet_ref{};
    std::string voyage_ref{};
    int container_count{};
    double reserve_amount{};
    int priority{};
    std::string peril_code{};
    std::string currency_code{};
    double sum_insured{};
    std::string insured_name{};
    std::string created_by{};
};

/// NordicFleetInspectionRater approves nordic fleet inspection for the nightly close.
class NordicFleetInspectionRater {
public:
    explicit NordicFleetInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetInspectionInput& in) const;
    double rateDiscount(const NordicFleetInspectionInput& in) const;
    double rateLoading(const NordicFleetInspectionInput& in) const;
    double rateLoadingForPeril(const NordicFleetInspectionInput& in) const;
    double rateDiscountByRoute(const NordicFleetInspectionInput& in) const;
    std::vector<std::string> validate(const NordicFleetInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
