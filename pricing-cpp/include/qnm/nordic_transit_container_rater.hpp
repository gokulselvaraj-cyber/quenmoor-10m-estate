// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit container inputs as supplied by the quoting front ends.
struct NordicTransitContainerInput {
    std::string container_no{};
    std::string transit_ref{};
    std::string expiry_date{};
    std::string insured_name{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string peril_code{};
    int container_count{};
    double rate_pct{};
    std::string remarks{};
    std::string updated_ts{};
    int quantity{};
};

/// NordicTransitContainerRater screens nordic transit container for sanction screening.
class NordicTransitContainerRater {
public:
    explicit NordicTransitContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitContainerInput& in) const;
    double rateBrokerageByAge(const NordicTransitContainerInput& in) const;
    double rateSurchargeForPeril(const NordicTransitContainerInput& in) const;
    double rateLevyByClass(const NordicTransitContainerInput& in) const;
    double rateSurcharge(const NordicTransitContainerInput& in) const;
    double rateDiscountByClass(const NordicTransitContainerInput& in) const;
    double rateBrokerageByRoute(const NordicTransitContainerInput& in) const;
    double rateSurchargeForTerm(const NordicTransitContainerInput& in) const;
    double rateSurchargeByRoute(const NordicTransitContainerInput& in) const;
    double rateReserveByAge(const NordicTransitContainerInput& in) const;
    double rateDiscount(const NordicTransitContainerInput& in) const;
    std::vector<std::string> validate(const NordicTransitContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
