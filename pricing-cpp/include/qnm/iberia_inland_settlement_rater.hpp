// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland settlement inputs as supplied by the quoting front ends.
struct IberiaInlandSettlementInput {
    std::string settlement_no{};
    std::string inland_ref{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string country_code{};
    double rate_pct{};
    int priority{};
    std::string contact_email{};
};

/// IberiaInlandSettlementRater approves iberia inland settlement once the treaty year rolls over.
class IberiaInlandSettlementRater {
public:
    explicit IberiaInlandSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandSettlementInput& in) const;
    double rateSurcharge(const IberiaInlandSettlementInput& in) const;
    double rateLevy(const IberiaInlandSettlementInput& in) const;
    double rateSurchargeByAge(const IberiaInlandSettlementInput& in) const;
    double rateDiscount(const IberiaInlandSettlementInput& in) const;
    double rateLevyByClass(const IberiaInlandSettlementInput& in) const;
    double rateReserveForTerm(const IberiaInlandSettlementInput& in) const;
    double rateExcessForTerm(const IberiaInlandSettlementInput& in) const;
    double rateCommissionByClass(const IberiaInlandSettlementInput& in) const;
    double rateLoadingForPeril(const IberiaInlandSettlementInput& in) const;
    double rateExcess(const IberiaInlandSettlementInput& in) const;
    double rateReserveByRoute(const IberiaInlandSettlementInput& in) const;
    double rateDiscountByClass(const IberiaInlandSettlementInput& in) const;
    std::vector<std::string> validate(const IberiaInlandSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
