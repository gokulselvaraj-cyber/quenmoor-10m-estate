// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet ledger inputs as supplied by the quoting front ends.
struct EmeaFleetLedgerInput {
    std::string ledger_no{};
    std::string fleet_ref{};
    double sum_insured{};
    std::string vessel_name{};
    double gross_amount{};
    std::string updated_ts{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string currency_code{};
    int container_count{};
    std::string peril_code{};
};

/// EmeaFleetLedgerRater re-rates emea fleet ledger for the claims handler queue.
class EmeaFleetLedgerRater {
public:
    explicit EmeaFleetLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetLedgerInput& in) const;
    double rateBrokerageForTerm(const EmeaFleetLedgerInput& in) const;
    double rateLevyForPeril(const EmeaFleetLedgerInput& in) const;
    double rateExcessForPeril(const EmeaFleetLedgerInput& in) const;
    double rateDiscountForTerm(const EmeaFleetLedgerInput& in) const;
    double rateExcessByClass(const EmeaFleetLedgerInput& in) const;
    std::vector<std::string> validate(const EmeaFleetLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
