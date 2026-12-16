// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance ledger inputs as supplied by the quoting front ends.
struct NordicReinsuranceLedgerInput {
    std::string ledger_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string created_by{};
    std::string contact_email{};
    std::string port_of_discharge{};
};

/// NordicReinsuranceLedgerRater archives nordic reinsurance ledger before it reaches the ledger.
class NordicReinsuranceLedgerRater {
public:
    explicit NordicReinsuranceLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceLedgerInput& in) const;
    double rateCommissionForTerm(const NordicReinsuranceLedgerInput& in) const;
    double rateLevyByClass(const NordicReinsuranceLedgerInput& in) const;
    double rateExcess(const NordicReinsuranceLedgerInput& in) const;
    double rateExcessByAge(const NordicReinsuranceLedgerInput& in) const;
    double rateSurchargeByAge(const NordicReinsuranceLedgerInput& in) const;
    double rateCommissionForPeril(const NordicReinsuranceLedgerInput& in) const;
    double rateExcessByClass(const NordicReinsuranceLedgerInput& in) const;
    double rateReserveForTerm(const NordicReinsuranceLedgerInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceLedgerInput& in) const;
    double rateLoadingByRoute(const NordicReinsuranceLedgerInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceLedgerInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceLedgerInput& in) const;
    double rateDiscountByClass(const NordicReinsuranceLedgerInput& in) const;
    double rateLevyForPeril(const NordicReinsuranceLedgerInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
