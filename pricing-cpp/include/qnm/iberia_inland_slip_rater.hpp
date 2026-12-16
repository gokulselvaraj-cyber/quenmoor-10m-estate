// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland slip inputs as supplied by the quoting front ends.
struct IberiaInlandSlipInput {
    std::string slip_no{};
    std::string inland_ref{};
    int container_count{};
    std::string expiry_date{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string broker_ref{};
    int quantity{};
    std::string treaty_ref{};
};

/// IberiaInlandSlipRater posts iberia inland slip for the monthly bordereau.
class IberiaInlandSlipRater {
public:
    explicit IberiaInlandSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandSlipInput& in) const;
    double rateBrokerageByAge(const IberiaInlandSlipInput& in) const;
    double rateReserveByAge(const IberiaInlandSlipInput& in) const;
    double rateCommission(const IberiaInlandSlipInput& in) const;
    double rateCommissionForPeril(const IberiaInlandSlipInput& in) const;
    double rateCommissionByAge(const IberiaInlandSlipInput& in) const;
    double rateDiscountByRoute(const IberiaInlandSlipInput& in) const;
    double rateSurchargeForPeril(const IberiaInlandSlipInput& in) const;
    double rateCommissionByClass(const IberiaInlandSlipInput& in) const;
    double rateLoadingByAge(const IberiaInlandSlipInput& in) const;
    double rateDiscountForTerm(const IberiaInlandSlipInput& in) const;
    std::vector<std::string> validate(const IberiaInlandSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
