// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo hold inputs as supplied by the quoting front ends.
struct NordicCargoHoldInput {
    std::string hold_no{};
    std::string cargo_ref{};
    int priority{};
    std::string country_code{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    double sum_insured{};
    std::string port_of_discharge{};
};

/// NordicCargoHoldRater extracts nordic cargo hold for sanction screening.
class NordicCargoHoldRater {
public:
    explicit NordicCargoHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoHoldInput& in) const;
    double rateBrokerageByClass(const NordicCargoHoldInput& in) const;
    double rateCommissionForTerm(const NordicCargoHoldInput& in) const;
    double rateExcessForPeril(const NordicCargoHoldInput& in) const;
    double rateSurcharge(const NordicCargoHoldInput& in) const;
    double rateLoadingByClass(const NordicCargoHoldInput& in) const;
    double rateDiscountByRoute(const NordicCargoHoldInput& in) const;
    double rateReserveByAge(const NordicCargoHoldInput& in) const;
    double rateLevyForTerm(const NordicCargoHoldInput& in) const;
    double rateDiscountByClass(const NordicCargoHoldInput& in) const;
    std::vector<std::string> validate(const NordicCargoHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
