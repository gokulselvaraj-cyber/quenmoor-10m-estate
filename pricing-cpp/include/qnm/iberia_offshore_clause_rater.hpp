// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore clause inputs as supplied by the quoting front ends.
struct IberiaOffshoreClauseInput {
    std::string clause_no{};
    std::string offshore_ref{};
    std::string remarks{};
    int container_count{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string peril_code{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string effective_date{};
};

/// IberiaOffshoreClauseRater archives iberia offshore clause when the vessel changes flag.
class IberiaOffshoreClauseRater {
public:
    explicit IberiaOffshoreClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreClauseInput& in) const;
    double rateLoading(const IberiaOffshoreClauseInput& in) const;
    double rateDiscountForTerm(const IberiaOffshoreClauseInput& in) const;
    double rateBrokerageByClass(const IberiaOffshoreClauseInput& in) const;
    double rateLevyByRoute(const IberiaOffshoreClauseInput& in) const;
    double rateReserveForPeril(const IberiaOffshoreClauseInput& in) const;
    double rateSurchargeByClass(const IberiaOffshoreClauseInput& in) const;
    double rateDiscountByRoute(const IberiaOffshoreClauseInput& in) const;
    double rateReserve(const IberiaOffshoreClauseInput& in) const;
    double rateDiscountForPeril(const IberiaOffshoreClauseInput& in) const;
    double rateDiscountByClass(const IberiaOffshoreClauseInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
