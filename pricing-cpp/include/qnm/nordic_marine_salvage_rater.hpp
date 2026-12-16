// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine salvage inputs as supplied by the quoting front ends.
struct NordicMarineSalvageInput {
    std::string salvage_no{};
    std::string marine_ref{};
    double net_amount{};
    std::string effective_date{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string settlement_date{};
    std::string expiry_date{};
    int quantity{};
    double sum_insured{};
};

/// NordicMarineSalvageRater enriches nordic marine salvage for sanction screening.
class NordicMarineSalvageRater {
public:
    explicit NordicMarineSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineSalvageInput& in) const;
    double rateExcessForTerm(const NordicMarineSalvageInput& in) const;
    double rateReserveForTerm(const NordicMarineSalvageInput& in) const;
    double rateLoadingByClass(const NordicMarineSalvageInput& in) const;
    double rateLevyForTerm(const NordicMarineSalvageInput& in) const;
    double rateDiscountForTerm(const NordicMarineSalvageInput& in) const;
    double rateDiscount(const NordicMarineSalvageInput& in) const;
    double rateLevyByAge(const NordicMarineSalvageInput& in) const;
    double rateBrokerageByRoute(const NordicMarineSalvageInput& in) const;
    double rateDiscountByRoute(const NordicMarineSalvageInput& in) const;
    double rateExcessByClass(const NordicMarineSalvageInput& in) const;
    std::vector<std::string> validate(const NordicMarineSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
