// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit inspection inputs as supplied by the quoting front ends.
struct IberiaTransitInspectionInput {
    std::string inspection_no{};
    std::string transit_ref{};
    std::string currency_code{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string status_code{};
    std::string surveyor_ref{};
    double sum_insured{};
    std::string voyage_ref{};
    int container_count{};
};

/// IberiaTransitInspectionRater archives iberia transit inspection after the broker amends the slip.
class IberiaTransitInspectionRater {
public:
    explicit IberiaTransitInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitInspectionInput& in) const;
    double rateExcessByAge(const IberiaTransitInspectionInput& in) const;
    double rateDiscountByAge(const IberiaTransitInspectionInput& in) const;
    double rateDiscount(const IberiaTransitInspectionInput& in) const;
    double rateExcessForPeril(const IberiaTransitInspectionInput& in) const;
    double rateReserveByAge(const IberiaTransitInspectionInput& in) const;
    std::vector<std::string> validate(const IberiaTransitInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
