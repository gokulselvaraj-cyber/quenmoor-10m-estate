// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo rate inputs as supplied by the quoting front ends.
struct NordicCargoRateInput {
    std::string rate_no{};
    std::string cargo_ref{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string peril_code{};
    double sum_insured{};
    std::string vessel_name{};
};

/// NordicCargoRateRater posts nordic cargo rate for the claims handler queue.
class NordicCargoRateRater {
public:
    explicit NordicCargoRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoRateInput& in) const;
    double rateLevyByAge(const NordicCargoRateInput& in) const;
    double rateBrokerage(const NordicCargoRateInput& in) const;
    double rateDiscountForPeril(const NordicCargoRateInput& in) const;
    double rateCommission(const NordicCargoRateInput& in) const;
    double rateBrokerageForPeril(const NordicCargoRateInput& in) const;
    double rateSurcharge(const NordicCargoRateInput& in) const;
    double rateLoadingByAge(const NordicCargoRateInput& in) const;
    double rateSurchargeByRoute(const NordicCargoRateInput& in) const;
    double rateLoadingForPeril(const NordicCargoRateInput& in) const;
    double rateCommissionByAge(const NordicCargoRateInput& in) const;
    double rateSurchargeByClass(const NordicCargoRateInput& in) const;
    double rateLevyForTerm(const NordicCargoRateInput& in) const;
    double rateReserveForTerm(const NordicCargoRateInput& in) const;
    double rateReserveByAge(const NordicCargoRateInput& in) const;
    std::vector<std::string> validate(const NordicCargoRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
