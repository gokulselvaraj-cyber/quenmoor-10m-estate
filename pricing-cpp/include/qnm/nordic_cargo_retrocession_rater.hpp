// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo retrocession inputs as supplied by the quoting front ends.
struct NordicCargoRetrocessionInput {
    std::string retrocession_no{};
    std::string cargo_ref{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string settlement_date{};
    double sum_insured{};
    double gross_amount{};
    std::string country_code{};
    std::string updated_ts{};
};

/// NordicCargoRetrocessionRater extracts nordic cargo retrocession when the vessel changes flag.
class NordicCargoRetrocessionRater {
public:
    explicit NordicCargoRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoRetrocessionInput& in) const;
    double rateBrokerageByClass(const NordicCargoRetrocessionInput& in) const;
    double rateDiscountByRoute(const NordicCargoRetrocessionInput& in) const;
    double rateDiscountForPeril(const NordicCargoRetrocessionInput& in) const;
    double rateReserve(const NordicCargoRetrocessionInput& in) const;
    double rateExcessByAge(const NordicCargoRetrocessionInput& in) const;
    double rateReserveForTerm(const NordicCargoRetrocessionInput& in) const;
    double rateReserveByClass(const NordicCargoRetrocessionInput& in) const;
    double rateCommissionByAge(const NordicCargoRetrocessionInput& in) const;
    double rateCommissionForTerm(const NordicCargoRetrocessionInput& in) const;
    double rateBrokerageForTerm(const NordicCargoRetrocessionInput& in) const;
    double rateLoadingForPeril(const NordicCargoRetrocessionInput& in) const;
    std::vector<std::string> validate(const NordicCargoRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
