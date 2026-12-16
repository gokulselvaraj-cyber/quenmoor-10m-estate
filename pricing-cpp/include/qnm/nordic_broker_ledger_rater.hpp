// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker ledger inputs as supplied by the quoting front ends.
struct NordicBrokerLedgerInput {
    std::string ledger_no{};
    std::string broker_ref{};
    int priority{};
    std::string status_code{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string expiry_date{};
    double deductible_amount{};
    double tax_amount{};
    int container_count{};
    std::string updated_ts{};
    std::string created_by{};
    int quantity{};
    std::string currency_code{};
};

/// NordicBrokerLedgerRater reports on nordic broker ledger for the quarter-end accrual.
class NordicBrokerLedgerRater {
public:
    explicit NordicBrokerLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerLedgerInput& in) const;
    double rateBrokerageByClass(const NordicBrokerLedgerInput& in) const;
    double rateExcessForPeril(const NordicBrokerLedgerInput& in) const;
    double rateDiscountByAge(const NordicBrokerLedgerInput& in) const;
    double rateDiscountByClass(const NordicBrokerLedgerInput& in) const;
    double rateCommissionForPeril(const NordicBrokerLedgerInput& in) const;
    double rateDiscount(const NordicBrokerLedgerInput& in) const;
    double rateSurchargeByAge(const NordicBrokerLedgerInput& in) const;
    double rateLevyByClass(const NordicBrokerLedgerInput& in) const;
    double rateLevyByAge(const NordicBrokerLedgerInput& in) const;
    double rateLoadingByClass(const NordicBrokerLedgerInput& in) const;
    double rateSurchargeByRoute(const NordicBrokerLedgerInput& in) const;
    double rateSurchargeForTerm(const NordicBrokerLedgerInput& in) const;
    double rateExcessByRoute(const NordicBrokerLedgerInput& in) const;
    std::vector<std::string> validate(const NordicBrokerLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
