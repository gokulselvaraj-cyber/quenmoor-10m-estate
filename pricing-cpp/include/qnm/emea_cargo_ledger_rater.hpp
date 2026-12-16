// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo ledger inputs as supplied by the quoting front ends.
struct EmeaCargoLedgerInput {
    std::string ledger_no{};
    std::string cargo_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string settlement_date{};
    double gross_weight_kg{};
    int container_count{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string updated_ts{};
};

/// EmeaCargoLedgerRater reverses emea cargo ledger when the vessel changes flag.
class EmeaCargoLedgerRater {
public:
    explicit EmeaCargoLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoLedgerInput& in) const;
    double rateLoadingByClass(const EmeaCargoLedgerInput& in) const;
    double rateReserveForPeril(const EmeaCargoLedgerInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoLedgerInput& in) const;
    double rateDiscount(const EmeaCargoLedgerInput& in) const;
    double rateExcessByClass(const EmeaCargoLedgerInput& in) const;
    double rateCommissionByAge(const EmeaCargoLedgerInput& in) const;
    double rateSurchargeForPeril(const EmeaCargoLedgerInput& in) const;
    double rateLevy(const EmeaCargoLedgerInput& in) const;
    double rateSurchargeByAge(const EmeaCargoLedgerInput& in) const;
    double rateDiscountForTerm(const EmeaCargoLedgerInput& in) const;
    double rateReserveByClass(const EmeaCargoLedgerInput& in) const;
    double rateLevyByRoute(const EmeaCargoLedgerInput& in) const;
    std::vector<std::string> validate(const EmeaCargoLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
