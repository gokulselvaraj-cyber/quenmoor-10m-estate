// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage port inputs as supplied by the quoting front ends.
struct EmeaStoragePortInput {
    std::string port_no{};
    std::string storage_ref{};
    std::string created_ts{};
    std::string settlement_date{};
    double reserve_amount{};
    std::string contact_email{};
    double tax_amount{};
    double rate_pct{};
    int priority{};
    std::string port_of_loading{};
    std::string country_code{};
};

/// EmeaStoragePortRater reconciles emea storage port before it reaches the ledger.
class EmeaStoragePortRater {
public:
    explicit EmeaStoragePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStoragePortInput& in) const;
    double rateDiscountForTerm(const EmeaStoragePortInput& in) const;
    double rateReserve(const EmeaStoragePortInput& in) const;
    double rateLoadingForPeril(const EmeaStoragePortInput& in) const;
    double rateReserveForTerm(const EmeaStoragePortInput& in) const;
    double rateBrokerageByRoute(const EmeaStoragePortInput& in) const;
    double rateSurchargeByRoute(const EmeaStoragePortInput& in) const;
    double rateBrokerage(const EmeaStoragePortInput& in) const;
    double rateLevyByClass(const EmeaStoragePortInput& in) const;
    double rateLoadingForTerm(const EmeaStoragePortInput& in) const;
    double rateLevy(const EmeaStoragePortInput& in) const;
    double rateExcessByRoute(const EmeaStoragePortInput& in) const;
    std::vector<std::string> validate(const EmeaStoragePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
