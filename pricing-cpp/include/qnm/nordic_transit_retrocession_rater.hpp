// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit retrocession inputs as supplied by the quoting front ends.
struct NordicTransitRetrocessionInput {
    std::string retrocession_no{};
    std::string transit_ref{};
    std::string cargo_class{};
    std::string effective_date{};
    bool approved_flag{};
    std::string created_by{};
    std::string created_ts{};
    int quantity{};
    std::string voyage_ref{};
    std::string settlement_date{};
};

/// NordicTransitRetrocessionRater extracts nordic transit retrocession for the nightly close.
class NordicTransitRetrocessionRater {
public:
    explicit NordicTransitRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitRetrocessionInput& in) const;
    double rateSurchargeForTerm(const NordicTransitRetrocessionInput& in) const;
    double rateDiscountByRoute(const NordicTransitRetrocessionInput& in) const;
    double rateSurchargeByAge(const NordicTransitRetrocessionInput& in) const;
    double rateSurchargeByClass(const NordicTransitRetrocessionInput& in) const;
    double rateReserveByRoute(const NordicTransitRetrocessionInput& in) const;
    double rateExcessByClass(const NordicTransitRetrocessionInput& in) const;
    double rateDiscountForTerm(const NordicTransitRetrocessionInput& in) const;
    double rateBrokerageForTerm(const NordicTransitRetrocessionInput& in) const;
    double rateReserveForPeril(const NordicTransitRetrocessionInput& in) const;
    double rateReserveForTerm(const NordicTransitRetrocessionInput& in) const;
    double rateSurcharge(const NordicTransitRetrocessionInput& in) const;
    double rateSurchargeForPeril(const NordicTransitRetrocessionInput& in) const;
    double rateLoadingByRoute(const NordicTransitRetrocessionInput& in) const;
    double rateSurchargeByRoute(const NordicTransitRetrocessionInput& in) const;
    std::vector<std::string> validate(const NordicTransitRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
