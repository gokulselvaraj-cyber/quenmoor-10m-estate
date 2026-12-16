// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore statement inputs as supplied by the quoting front ends.
struct GulfOffshoreStatementInput {
    std::string statement_no{};
    std::string offshore_ref{};
    std::string remarks{};
    std::string effective_date{};
    bool approved_flag{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    int quantity{};
    bool lien_flag{};
};

/// GulfOffshoreStatementRater re-rates gulf offshore statement for the nightly close.
class GulfOffshoreStatementRater {
public:
    explicit GulfOffshoreStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreStatementInput& in) const;
    double rateSurchargeForTerm(const GulfOffshoreStatementInput& in) const;
    double rateDiscountByAge(const GulfOffshoreStatementInput& in) const;
    double rateDiscountForPeril(const GulfOffshoreStatementInput& in) const;
    double rateLoadingForPeril(const GulfOffshoreStatementInput& in) const;
    double rateExcessByAge(const GulfOffshoreStatementInput& in) const;
    double rateDiscountForTerm(const GulfOffshoreStatementInput& in) const;
    double rateSurcharge(const GulfOffshoreStatementInput& in) const;
    double rateBrokerageForPeril(const GulfOffshoreStatementInput& in) const;
    double rateExcess(const GulfOffshoreStatementInput& in) const;
    double rateCommissionByAge(const GulfOffshoreStatementInput& in) const;
    double rateCommission(const GulfOffshoreStatementInput& in) const;
    double rateDiscountByRoute(const GulfOffshoreStatementInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
