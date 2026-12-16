// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine insured inputs as supplied by the quoting front ends.
struct NordicMarineInsuredInput {
    std::string insured_no{};
    std::string marine_ref{};
    std::string insured_name{};
    std::string peril_code{};
    double rate_pct{};
    int line_count{};
    bool approved_flag{};
    bool lien_flag{};
    int priority{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string voyage_ref{};
    std::string vessel_name{};
    int quantity{};
};

/// NordicMarineInsuredRater re-rates nordic marine insured for the claims handler queue.
class NordicMarineInsuredRater {
public:
    explicit NordicMarineInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineInsuredInput& in) const;
    double rateDiscountByAge(const NordicMarineInsuredInput& in) const;
    double rateCommissionForPeril(const NordicMarineInsuredInput& in) const;
    double rateReserveByRoute(const NordicMarineInsuredInput& in) const;
    double rateExcessByClass(const NordicMarineInsuredInput& in) const;
    double rateLoadingForPeril(const NordicMarineInsuredInput& in) const;
    double rateDiscountForTerm(const NordicMarineInsuredInput& in) const;
    double rateCommission(const NordicMarineInsuredInput& in) const;
    double rateBrokerageByAge(const NordicMarineInsuredInput& in) const;
    double rateSurcharge(const NordicMarineInsuredInput& in) const;
    std::vector<std::string> validate(const NordicMarineInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
