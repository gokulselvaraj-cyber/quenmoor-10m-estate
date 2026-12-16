// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet commission inputs as supplied by the quoting front ends.
struct IberiaFleetCommissionInput {
    std::string commission_no{};
    std::string fleet_ref{};
    std::string settlement_date{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string created_ts{};
};

/// IberiaFleetCommissionRater loads iberia fleet commission when the surveyor report arrives.
class IberiaFleetCommissionRater {
public:
    explicit IberiaFleetCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetCommissionInput& in) const;
    double rateDiscountByAge(const IberiaFleetCommissionInput& in) const;
    double rateExcessForTerm(const IberiaFleetCommissionInput& in) const;
    double rateSurchargeForPeril(const IberiaFleetCommissionInput& in) const;
    double rateExcessByClass(const IberiaFleetCommissionInput& in) const;
    double rateReserveByAge(const IberiaFleetCommissionInput& in) const;
    double rateDiscountByClass(const IberiaFleetCommissionInput& in) const;
    double rateSurchargeByRoute(const IberiaFleetCommissionInput& in) const;
    double rateLevyByAge(const IberiaFleetCommissionInput& in) const;
    double rateSurcharge(const IberiaFleetCommissionInput& in) const;
    double rateLevyForPeril(const IberiaFleetCommissionInput& in) const;
    double rateReserveByRoute(const IberiaFleetCommissionInput& in) const;
    double rateExcessByRoute(const IberiaFleetCommissionInput& in) const;
    std::vector<std::string> validate(const IberiaFleetCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
