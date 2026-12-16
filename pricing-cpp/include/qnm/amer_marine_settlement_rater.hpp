// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine settlement inputs as supplied by the quoting front ends.
struct AmerMarineSettlementInput {
    std::string settlement_no{};
    std::string marine_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string peril_code{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string contact_email{};
    double exposure_amount{};
};

/// AmerMarineSettlementRater validates amer marine settlement once the treaty year rolls over.
class AmerMarineSettlementRater {
public:
    explicit AmerMarineSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineSettlementInput& in) const;
    double rateLoading(const AmerMarineSettlementInput& in) const;
    double rateReserve(const AmerMarineSettlementInput& in) const;
    double rateDiscount(const AmerMarineSettlementInput& in) const;
    double rateSurchargeForTerm(const AmerMarineSettlementInput& in) const;
    double rateExcessForPeril(const AmerMarineSettlementInput& in) const;
    double rateLevyByAge(const AmerMarineSettlementInput& in) const;
    double rateDiscountByRoute(const AmerMarineSettlementInput& in) const;
    double rateCommissionForTerm(const AmerMarineSettlementInput& in) const;
    double rateDiscountForTerm(const AmerMarineSettlementInput& in) const;
    double rateLoadingForPeril(const AmerMarineSettlementInput& in) const;
    double rateLevyByClass(const AmerMarineSettlementInput& in) const;
    double rateBrokerageByAge(const AmerMarineSettlementInput& in) const;
    double rateReserveByAge(const AmerMarineSettlementInput& in) const;
    std::vector<std::string> validate(const AmerMarineSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
