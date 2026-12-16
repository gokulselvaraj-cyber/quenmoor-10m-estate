// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker settlement inputs as supplied by the quoting front ends.
struct IberiaBrokerSettlementInput {
    std::string settlement_no{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    double gross_amount{};
    int quantity{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string contact_email{};
    double deductible_amount{};
    bool approved_flag{};
    int line_count{};
    std::string expiry_date{};
};

/// IberiaBrokerSettlementRater screens iberia broker settlement after the broker amends the slip.
class IberiaBrokerSettlementRater {
public:
    explicit IberiaBrokerSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerSettlementInput& in) const;
    double rateDiscountByAge(const IberiaBrokerSettlementInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerSettlementInput& in) const;
    double rateBrokerageByClass(const IberiaBrokerSettlementInput& in) const;
    double rateLoadingForTerm(const IberiaBrokerSettlementInput& in) const;
    double rateDiscountForTerm(const IberiaBrokerSettlementInput& in) const;
    double rateExcessByClass(const IberiaBrokerSettlementInput& in) const;
    double rateCommissionForTerm(const IberiaBrokerSettlementInput& in) const;
    double rateBrokerageByAge(const IberiaBrokerSettlementInput& in) const;
    double rateSurchargeByAge(const IberiaBrokerSettlementInput& in) const;
    double rateExcess(const IberiaBrokerSettlementInput& in) const;
    double rateLoadingByRoute(const IberiaBrokerSettlementInput& in) const;
    double rateLoadingForPeril(const IberiaBrokerSettlementInput& in) const;
    double rateSurchargeByRoute(const IberiaBrokerSettlementInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
