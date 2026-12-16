// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore clause inputs as supplied by the quoting front ends.
struct GulfOffshoreClauseInput {
    std::string clause_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    bool lien_flag{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string country_code{};
    int container_count{};
    double sum_insured{};
    double tax_amount{};
};

/// GulfOffshoreClauseRater screens gulf offshore clause so finance can reconcile.
class GulfOffshoreClauseRater {
public:
    explicit GulfOffshoreClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreClauseInput& in) const;
    double rateBrokerageByAge(const GulfOffshoreClauseInput& in) const;
    double rateReserveByAge(const GulfOffshoreClauseInput& in) const;
    double rateDiscountByAge(const GulfOffshoreClauseInput& in) const;
    double rateSurchargeForTerm(const GulfOffshoreClauseInput& in) const;
    double rateLevyForTerm(const GulfOffshoreClauseInput& in) const;
    double rateDiscount(const GulfOffshoreClauseInput& in) const;
    double rateExcessForPeril(const GulfOffshoreClauseInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
