// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance voyage inputs as supplied by the quoting front ends.
struct NordicReinsuranceVoyageInput {
    std::string voyage_no{};
    std::string reinsurance_ref{};
    int line_count{};
    std::string created_ts{};
    std::string settlement_date{};
    bool approved_flag{};
    double sum_insured{};
    std::string effective_date{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string expiry_date{};
};

/// NordicReinsuranceVoyageRater recalculates nordic reinsurance voyage before it reaches the ledger.
class NordicReinsuranceVoyageRater {
public:
    explicit NordicReinsuranceVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceVoyageInput& in) const;
    double rateBrokerage(const NordicReinsuranceVoyageInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceVoyageInput& in) const;
    double rateSurchargeByClass(const NordicReinsuranceVoyageInput& in) const;
    double rateBrokerageByAge(const NordicReinsuranceVoyageInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceVoyageInput& in) const;
    double rateDiscountForTerm(const NordicReinsuranceVoyageInput& in) const;
    double rateDiscountByRoute(const NordicReinsuranceVoyageInput& in) const;
    double rateLoadingByClass(const NordicReinsuranceVoyageInput& in) const;
    double rateLoadingByRoute(const NordicReinsuranceVoyageInput& in) const;
    double rateDiscount(const NordicReinsuranceVoyageInput& in) const;
    double rateSurcharge(const NordicReinsuranceVoyageInput& in) const;
    double rateDiscountForPeril(const NordicReinsuranceVoyageInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
