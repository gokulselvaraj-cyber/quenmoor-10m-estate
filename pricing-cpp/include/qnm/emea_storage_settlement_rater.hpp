// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage settlement inputs as supplied by the quoting front ends.
struct EmeaStorageSettlementInput {
    std::string settlement_no{};
    std::string storage_ref{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string country_code{};
    std::string surveyor_ref{};
    bool approved_flag{};
    bool lien_flag{};
    double exposure_amount{};
};

/// EmeaStorageSettlementRater reports on emea storage settlement before it reaches the ledger.
class EmeaStorageSettlementRater {
public:
    explicit EmeaStorageSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageSettlementInput& in) const;
    double rateLevyByRoute(const EmeaStorageSettlementInput& in) const;
    double rateLoadingByClass(const EmeaStorageSettlementInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageSettlementInput& in) const;
    double rateLoadingByRoute(const EmeaStorageSettlementInput& in) const;
    double rateLevy(const EmeaStorageSettlementInput& in) const;
    double rateSurchargeByAge(const EmeaStorageSettlementInput& in) const;
    double rateLevyForPeril(const EmeaStorageSettlementInput& in) const;
    double rateExcess(const EmeaStorageSettlementInput& in) const;
    double rateReserve(const EmeaStorageSettlementInput& in) const;
    double rateReserveByRoute(const EmeaStorageSettlementInput& in) const;
    std::vector<std::string> validate(const EmeaStorageSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
