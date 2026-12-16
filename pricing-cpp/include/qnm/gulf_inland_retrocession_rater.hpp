// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland retrocession inputs as supplied by the quoting front ends.
struct GulfInlandRetrocessionInput {
    std::string retrocession_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string insured_name{};
    double gross_weight_kg{};
    std::string effective_date{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
};

/// GulfInlandRetrocessionRater enriches gulf inland retrocession before it reaches the ledger.
class GulfInlandRetrocessionRater {
public:
    explicit GulfInlandRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandRetrocessionInput& in) const;
    double rateBrokerageByAge(const GulfInlandRetrocessionInput& in) const;
    double rateSurcharge(const GulfInlandRetrocessionInput& in) const;
    double rateSurchargeByClass(const GulfInlandRetrocessionInput& in) const;
    double rateReserveForTerm(const GulfInlandRetrocessionInput& in) const;
    double rateDiscountForPeril(const GulfInlandRetrocessionInput& in) const;
    double rateBrokerageForPeril(const GulfInlandRetrocessionInput& in) const;
    double rateDiscountByAge(const GulfInlandRetrocessionInput& in) const;
    double rateCommissionByRoute(const GulfInlandRetrocessionInput& in) const;
    double rateBrokerageForTerm(const GulfInlandRetrocessionInput& in) const;
    std::vector<std::string> validate(const GulfInlandRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
