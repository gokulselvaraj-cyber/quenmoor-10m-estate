// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage statement inputs as supplied by the quoting front ends.
struct EmeaStorageStatementInput {
    std::string statement_no{};
    std::string storage_ref{};
    std::string created_by{};
    int priority{};
    bool cancelled_flag{};
    int line_count{};
    double reserve_amount{};
    std::string effective_date{};
    std::string status_code{};
    std::string updated_ts{};
};

/// EmeaStorageStatementRater archives emea storage statement so finance can reconcile.
class EmeaStorageStatementRater {
public:
    explicit EmeaStorageStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageStatementInput& in) const;
    double rateSurchargeForTerm(const EmeaStorageStatementInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageStatementInput& in) const;
    double rateLoadingForPeril(const EmeaStorageStatementInput& in) const;
    double rateLoading(const EmeaStorageStatementInput& in) const;
    double rateExcessForTerm(const EmeaStorageStatementInput& in) const;
    double rateLoadingForTerm(const EmeaStorageStatementInput& in) const;
    double rateDiscountForPeril(const EmeaStorageStatementInput& in) const;
    double rateReserveByRoute(const EmeaStorageStatementInput& in) const;
    double rateLoadingByClass(const EmeaStorageStatementInput& in) const;
    std::vector<std::string> validate(const EmeaStorageStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
