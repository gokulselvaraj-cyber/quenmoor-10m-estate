// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore settlement inputs as supplied by the quoting front ends.
struct GulfOffshoreSettlementInput {
    std::string settlement_no{};
    std::string offshore_ref{};
    std::string country_code{};
    double sum_insured{};
    std::string settlement_date{};
    std::string treaty_ref{};
    double deductible_amount{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string contact_email{};
    double gross_amount{};
};

/// GulfOffshoreSettlementRater recalculates gulf offshore settlement before it reaches the ledger.
class GulfOffshoreSettlementRater {
public:
    explicit GulfOffshoreSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreSettlementInput& in) const;
    double rateDiscountForPeril(const GulfOffshoreSettlementInput& in) const;
    double rateBrokerageByAge(const GulfOffshoreSettlementInput& in) const;
    double rateLevyByRoute(const GulfOffshoreSettlementInput& in) const;
    double rateBrokerageForPeril(const GulfOffshoreSettlementInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
