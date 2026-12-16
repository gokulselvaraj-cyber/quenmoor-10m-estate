// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine voyage inputs as supplied by the quoting front ends.
struct EmeaMarineVoyageInput {
    std::string voyage_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    double gross_amount{};
    int container_count{};
    double net_amount{};
    std::string settlement_date{};
    double sum_insured{};
    std::string effective_date{};
    double tax_amount{};
    std::string peril_code{};
    bool approved_flag{};
    std::string created_ts{};
};

/// EmeaMarineVoyageRater loads emea marine voyage for the quarter-end accrual.
class EmeaMarineVoyageRater {
public:
    explicit EmeaMarineVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineVoyageInput& in) const;
    double rateExcessByAge(const EmeaMarineVoyageInput& in) const;
    double rateBrokerageByRoute(const EmeaMarineVoyageInput& in) const;
    double rateCommissionForTerm(const EmeaMarineVoyageInput& in) const;
    double rateReserveByRoute(const EmeaMarineVoyageInput& in) const;
    double rateSurchargeForPeril(const EmeaMarineVoyageInput& in) const;
    double rateDiscountForTerm(const EmeaMarineVoyageInput& in) const;
    std::vector<std::string> validate(const EmeaMarineVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
