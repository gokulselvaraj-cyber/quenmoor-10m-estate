// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage policy inputs as supplied by the quoting front ends.
struct EmeaStoragePolicyInput {
    std::string policy_no{};
    std::string storage_ref{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string contact_email{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string expiry_date{};
    double net_amount{};
    std::string insured_name{};
};

/// EmeaStoragePolicyRater re-rates emea storage policy before it reaches the ledger.
class EmeaStoragePolicyRater {
public:
    explicit EmeaStoragePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStoragePolicyInput& in) const;
    double rateExcessByClass(const EmeaStoragePolicyInput& in) const;
    double rateReserveForPeril(const EmeaStoragePolicyInput& in) const;
    double rateSurchargeForTerm(const EmeaStoragePolicyInput& in) const;
    double rateLevyByAge(const EmeaStoragePolicyInput& in) const;
    double rateLoadingByAge(const EmeaStoragePolicyInput& in) const;
    double rateSurchargeForPeril(const EmeaStoragePolicyInput& in) const;
    double rateCommission(const EmeaStoragePolicyInput& in) const;
    double rateReserveByAge(const EmeaStoragePolicyInput& in) const;
    std::vector<std::string> validate(const EmeaStoragePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
