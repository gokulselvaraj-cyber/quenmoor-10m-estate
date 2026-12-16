// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage statement inputs as supplied by the quoting front ends.
struct ApacStorageStatementInput {
    std::string statement_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string contact_email{};
    int container_count{};
    double net_amount{};
    std::string treaty_ref{};
    std::string currency_code{};
    std::string settlement_date{};
    bool approved_flag{};
    double sum_insured{};
};

/// ApacStorageStatementRater archives apac storage statement once the treaty year rolls over.
class ApacStorageStatementRater {
public:
    explicit ApacStorageStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageStatementInput& in) const;
    double rateLoading(const ApacStorageStatementInput& in) const;
    double rateBrokerageByClass(const ApacStorageStatementInput& in) const;
    double rateLevy(const ApacStorageStatementInput& in) const;
    double rateDiscountByRoute(const ApacStorageStatementInput& in) const;
    double rateExcessForPeril(const ApacStorageStatementInput& in) const;
    double rateLevyForPeril(const ApacStorageStatementInput& in) const;
    double rateCommissionByRoute(const ApacStorageStatementInput& in) const;
    double rateCommissionByAge(const ApacStorageStatementInput& in) const;
    double rateLoadingByRoute(const ApacStorageStatementInput& in) const;
    std::vector<std::string> validate(const ApacStorageStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
