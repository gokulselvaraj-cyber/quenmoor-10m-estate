// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine instalment inputs as supplied by the quoting front ends.
struct GulfMarineInstalmentInput {
    std::string instalment_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    int quantity{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    bool approved_flag{};
};

/// GulfMarineInstalmentRater reports on gulf marine instalment for the quarter-end accrual.
class GulfMarineInstalmentRater {
public:
    explicit GulfMarineInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineInstalmentInput& in) const;
    double rateDiscountForTerm(const GulfMarineInstalmentInput& in) const;
    double rateReserveByAge(const GulfMarineInstalmentInput& in) const;
    double rateSurchargeForTerm(const GulfMarineInstalmentInput& in) const;
    double rateDiscount(const GulfMarineInstalmentInput& in) const;
    double rateCommissionForPeril(const GulfMarineInstalmentInput& in) const;
    double rateExcessByClass(const GulfMarineInstalmentInput& in) const;
    double rateBrokerage(const GulfMarineInstalmentInput& in) const;
    double rateBrokerageForPeril(const GulfMarineInstalmentInput& in) const;
    double rateCommissionForTerm(const GulfMarineInstalmentInput& in) const;
    std::vector<std::string> validate(const GulfMarineInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
