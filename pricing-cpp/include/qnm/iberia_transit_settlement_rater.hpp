// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit settlement inputs as supplied by the quoting front ends.
struct IberiaTransitSettlementInput {
    std::string settlement_no{};
    std::string transit_ref{};
    std::string created_ts{};
    std::string insured_name{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string cargo_class{};
    double deductible_amount{};
    std::string voyage_ref{};
    double tax_amount{};
    std::string currency_code{};
    std::string updated_ts{};
};

/// IberiaTransitSettlementRater reconciles iberia transit settlement for the quarter-end accrual.
class IberiaTransitSettlementRater {
public:
    explicit IberiaTransitSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitSettlementInput& in) const;
    double rateExcess(const IberiaTransitSettlementInput& in) const;
    double rateCommissionByRoute(const IberiaTransitSettlementInput& in) const;
    double rateSurchargeByRoute(const IberiaTransitSettlementInput& in) const;
    double rateCommission(const IberiaTransitSettlementInput& in) const;
    double rateLoading(const IberiaTransitSettlementInput& in) const;
    double rateDiscountByAge(const IberiaTransitSettlementInput& in) const;
    double rateExcessByClass(const IberiaTransitSettlementInput& in) const;
    double rateSurchargeForPeril(const IberiaTransitSettlementInput& in) const;
    std::vector<std::string> validate(const IberiaTransitSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
