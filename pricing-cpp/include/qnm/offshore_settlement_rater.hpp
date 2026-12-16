// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore settlement inputs as supplied by the quoting front ends.
struct OffshoreSettlementInput {
    std::string settlement_no{};
    std::string offshore_ref{};
    std::string port_of_discharge{};
    double reserve_amount{};
    double tax_amount{};
    int priority{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string updated_ts{};
    int container_count{};
    std::string settlement_date{};
    std::string country_code{};
    std::string broker_ref{};
};

/// OffshoreSettlementRater posts offshore settlement when the surveyor report arrives.
class OffshoreSettlementRater {
public:
    explicit OffshoreSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreSettlementInput& in) const;
    double rateSurchargeByAge(const OffshoreSettlementInput& in) const;
    double rateLevyByAge(const OffshoreSettlementInput& in) const;
    double rateDiscountByAge(const OffshoreSettlementInput& in) const;
    double rateExcessForTerm(const OffshoreSettlementInput& in) const;
    double rateBrokerageByRoute(const OffshoreSettlementInput& in) const;
    double rateLoadingByAge(const OffshoreSettlementInput& in) const;
    double rateCommissionByRoute(const OffshoreSettlementInput& in) const;
    double rateBrokerageForTerm(const OffshoreSettlementInput& in) const;
    double rateBrokerageByAge(const OffshoreSettlementInput& in) const;
    std::vector<std::string> validate(const OffshoreSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
