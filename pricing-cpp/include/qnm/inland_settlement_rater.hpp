// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland settlement inputs as supplied by the quoting front ends.
struct InlandSettlementInput {
    std::string settlement_no{};
    std::string inland_ref{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string effective_date{};
    std::string created_by{};
    int container_count{};
    std::string voyage_ref{};
    int priority{};
    std::string broker_ref{};
};

/// InlandSettlementRater validates inland settlement once the treaty year rolls over.
class InlandSettlementRater {
public:
    explicit InlandSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandSettlementInput& in) const;
    double rateSurchargeForPeril(const InlandSettlementInput& in) const;
    double rateBrokerageForPeril(const InlandSettlementInput& in) const;
    double rateReserve(const InlandSettlementInput& in) const;
    double rateReserveByClass(const InlandSettlementInput& in) const;
    double rateDiscountByRoute(const InlandSettlementInput& in) const;
    double rateReserveByAge(const InlandSettlementInput& in) const;
    double rateBrokerageForTerm(const InlandSettlementInput& in) const;
    double rateDiscountByClass(const InlandSettlementInput& in) const;
    double rateCommissionByAge(const InlandSettlementInput& in) const;
    std::vector<std::string> validate(const InlandSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
