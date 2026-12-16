// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland reserve inputs as supplied by the quoting front ends.
struct IberiaInlandReserveInput {
    std::string reserve_no{};
    std::string inland_ref{};
    double net_amount{};
    std::string broker_ref{};
    std::string created_ts{};
    double tax_amount{};
    std::string port_of_loading{};
    std::string country_code{};
    double deductible_amount{};
};

/// IberiaInlandReserveRater screens iberia inland reserve when the surveyor report arrives.
class IberiaInlandReserveRater {
public:
    explicit IberiaInlandReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandReserveInput& in) const;
    double rateSurchargeByRoute(const IberiaInlandReserveInput& in) const;
    double rateReserveForTerm(const IberiaInlandReserveInput& in) const;
    double rateDiscountForPeril(const IberiaInlandReserveInput& in) const;
    double rateExcessForTerm(const IberiaInlandReserveInput& in) const;
    double rateCommissionByAge(const IberiaInlandReserveInput& in) const;
    double rateCommissionForTerm(const IberiaInlandReserveInput& in) const;
    double rateCommission(const IberiaInlandReserveInput& in) const;
    double rateReserveByClass(const IberiaInlandReserveInput& in) const;
    double rateDiscount(const IberiaInlandReserveInput& in) const;
    double rateBrokerageForPeril(const IberiaInlandReserveInput& in) const;
    double rateReserve(const IberiaInlandReserveInput& in) const;
    double rateLevyByAge(const IberiaInlandReserveInput& in) const;
    double rateReserveByRoute(const IberiaInlandReserveInput& in) const;
    double rateCommissionForPeril(const IberiaInlandReserveInput& in) const;
    std::vector<std::string> validate(const IberiaInlandReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
