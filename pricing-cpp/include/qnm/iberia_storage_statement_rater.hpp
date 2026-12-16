// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage statement inputs as supplied by the quoting front ends.
struct IberiaStorageStatementInput {
    std::string statement_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string updated_ts{};
    bool lien_flag{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string cargo_class{};
    double sum_insured{};
    std::string expiry_date{};
    int line_count{};
};

/// IberiaStorageStatementRater screens iberia storage statement when the surveyor report arrives.
class IberiaStorageStatementRater {
public:
    explicit IberiaStorageStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageStatementInput& in) const;
    double rateLevy(const IberiaStorageStatementInput& in) const;
    double rateCommissionForTerm(const IberiaStorageStatementInput& in) const;
    double rateBrokerageByRoute(const IberiaStorageStatementInput& in) const;
    double rateDiscountForTerm(const IberiaStorageStatementInput& in) const;
    double rateSurchargeForTerm(const IberiaStorageStatementInput& in) const;
    double rateLoading(const IberiaStorageStatementInput& in) const;
    std::vector<std::string> validate(const IberiaStorageStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
