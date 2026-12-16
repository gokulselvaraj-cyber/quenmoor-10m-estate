// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage bordereau inputs as supplied by the quoting front ends.
struct EmeaStorageBordereauInput {
    std::string bordereau_no{};
    std::string storage_ref{};
    std::string settlement_date{};
    std::string created_by{};
    std::string effective_date{};
    std::string voyage_ref{};
    bool lien_flag{};
    double rate_pct{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string status_code{};
};

/// EmeaStorageBordereauRater re-rates emea storage bordereau for the quarter-end accrual.
class EmeaStorageBordereauRater {
public:
    explicit EmeaStorageBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageBordereauInput& in) const;
    double rateSurcharge(const EmeaStorageBordereauInput& in) const;
    double rateDiscount(const EmeaStorageBordereauInput& in) const;
    double rateReserveByClass(const EmeaStorageBordereauInput& in) const;
    double rateCommissionByRoute(const EmeaStorageBordereauInput& in) const;
    double rateExcessByClass(const EmeaStorageBordereauInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageBordereauInput& in) const;
    double rateSurchargeByClass(const EmeaStorageBordereauInput& in) const;
    double rateReserveByAge(const EmeaStorageBordereauInput& in) const;
    double rateExcessForPeril(const EmeaStorageBordereauInput& in) const;
    double rateBrokerageByAge(const EmeaStorageBordereauInput& in) const;
    double rateBrokerage(const EmeaStorageBordereauInput& in) const;
    double rateBrokerageByClass(const EmeaStorageBordereauInput& in) const;
    double rateLevy(const EmeaStorageBordereauInput& in) const;
    std::vector<std::string> validate(const EmeaStorageBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
