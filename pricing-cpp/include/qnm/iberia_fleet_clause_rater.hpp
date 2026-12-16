// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet clause inputs as supplied by the quoting front ends.
struct IberiaFleetClauseInput {
    std::string clause_no{};
    std::string fleet_ref{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string expiry_date{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string insured_name{};
    std::string broker_ref{};
};

/// IberiaFleetClauseRater posts iberia fleet clause for sanction screening.
class IberiaFleetClauseRater {
public:
    explicit IberiaFleetClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetClauseInput& in) const;
    double rateCommissionForPeril(const IberiaFleetClauseInput& in) const;
    double rateExcessByClass(const IberiaFleetClauseInput& in) const;
    double rateSurchargeByRoute(const IberiaFleetClauseInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetClauseInput& in) const;
    double rateBrokerageByRoute(const IberiaFleetClauseInput& in) const;
    double rateDiscountByClass(const IberiaFleetClauseInput& in) const;
    std::vector<std::string> validate(const IberiaFleetClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
