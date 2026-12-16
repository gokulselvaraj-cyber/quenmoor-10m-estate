// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage settlement inputs as supplied by the quoting front ends.
struct AmerStorageSettlementInput {
    std::string settlement_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string updated_ts{};
    int line_count{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
};

/// AmerStorageSettlementRater reports on amer storage settlement when the surveyor report arrives.
class AmerStorageSettlementRater {
public:
    explicit AmerStorageSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageSettlementInput& in) const;
    double rateBrokerageForPeril(const AmerStorageSettlementInput& in) const;
    double rateCommissionByRoute(const AmerStorageSettlementInput& in) const;
    double rateLevyForTerm(const AmerStorageSettlementInput& in) const;
    double rateDiscountByClass(const AmerStorageSettlementInput& in) const;
    double rateDiscount(const AmerStorageSettlementInput& in) const;
    double rateSurchargeByAge(const AmerStorageSettlementInput& in) const;
    double rateSurchargeByRoute(const AmerStorageSettlementInput& in) const;
    double rateLevyByClass(const AmerStorageSettlementInput& in) const;
    double rateBrokerageByAge(const AmerStorageSettlementInput& in) const;
    std::vector<std::string> validate(const AmerStorageSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
