// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine statement inputs as supplied by the quoting front ends.
struct IberiaMarineStatementInput {
    std::string statement_no{};
    std::string marine_ref{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string expiry_date{};
    double sum_insured{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string updated_ts{};
    bool cancelled_flag{};
};

/// IberiaMarineStatementRater flags iberia marine statement for the quarter-end accrual.
class IberiaMarineStatementRater {
public:
    explicit IberiaMarineStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineStatementInput& in) const;
    double rateLoadingByRoute(const IberiaMarineStatementInput& in) const;
    double rateCommissionByAge(const IberiaMarineStatementInput& in) const;
    double rateReserveByAge(const IberiaMarineStatementInput& in) const;
    double rateSurcharge(const IberiaMarineStatementInput& in) const;
    std::vector<std::string> validate(const IberiaMarineStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
