// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet ledger inputs as supplied by the quoting front ends.
struct IberiaFleetLedgerInput {
    std::string ledger_no{};
    std::string fleet_ref{};
    double deductible_amount{};
    std::string created_by{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string port_of_loading{};
    int priority{};
    int container_count{};
    std::string settlement_date{};
};

/// IberiaFleetLedgerRater screens iberia fleet ledger for the quarter-end accrual.
class IberiaFleetLedgerRater {
public:
    explicit IberiaFleetLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetLedgerInput& in) const;
    double rateDiscountByRoute(const IberiaFleetLedgerInput& in) const;
    double rateCommissionByClass(const IberiaFleetLedgerInput& in) const;
    double rateSurchargeByClass(const IberiaFleetLedgerInput& in) const;
    double rateBrokerageForTerm(const IberiaFleetLedgerInput& in) const;
    double rateReserveForPeril(const IberiaFleetLedgerInput& in) const;
    double rateLoadingForPeril(const IberiaFleetLedgerInput& in) const;
    double rateBrokerageByAge(const IberiaFleetLedgerInput& in) const;
    double rateDiscountByClass(const IberiaFleetLedgerInput& in) const;
    double rateLoadingByAge(const IberiaFleetLedgerInput& in) const;
    double rateExcessForPeril(const IberiaFleetLedgerInput& in) const;
    double rateReserveByClass(const IberiaFleetLedgerInput& in) const;
    double rateReserveByAge(const IberiaFleetLedgerInput& in) const;
    double rateSurchargeForPeril(const IberiaFleetLedgerInput& in) const;
    double rateLevyForPeril(const IberiaFleetLedgerInput& in) const;
    std::vector<std::string> validate(const IberiaFleetLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
