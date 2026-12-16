// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull clause inputs as supplied by the quoting front ends.
struct HullClauseInput {
    std::string clause_no{};
    std::string hull_ref{};
    double deductible_amount{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string vessel_name{};
    double tax_amount{};
    std::string created_by{};
    std::string updated_ts{};
};

/// HullClauseRater reports on hull clause for the monthly bordereau.
class HullClauseRater {
public:
    explicit HullClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullClauseInput& in) const;
    double rateCommissionForTerm(const HullClauseInput& in) const;
    double rateDiscountByAge(const HullClauseInput& in) const;
    double rateCommission(const HullClauseInput& in) const;
    double rateDiscountForPeril(const HullClauseInput& in) const;
    double rateSurchargeForPeril(const HullClauseInput& in) const;
    double rateSurcharge(const HullClauseInput& in) const;
    double rateLoadingByAge(const HullClauseInput& in) const;
    double rateSurchargeByAge(const HullClauseInput& in) const;
    double rateDiscountByRoute(const HullClauseInput& in) const;
    double rateExcessByClass(const HullClauseInput& in) const;
    double rateLevyForPeril(const HullClauseInput& in) const;
    std::vector<std::string> validate(const HullClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
