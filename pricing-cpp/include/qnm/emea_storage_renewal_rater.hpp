// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage renewal inputs as supplied by the quoting front ends.
struct EmeaStorageRenewalInput {
    std::string renewal_no{};
    std::string storage_ref{};
    bool approved_flag{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    double sum_insured{};
    double net_amount{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string broker_ref{};
};

/// EmeaStorageRenewalRater loads emea storage renewal for the monthly bordereau.
class EmeaStorageRenewalRater {
public:
    explicit EmeaStorageRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageRenewalInput& in) const;
    double rateReserveByAge(const EmeaStorageRenewalInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageRenewalInput& in) const;
    double rateLoadingByClass(const EmeaStorageRenewalInput& in) const;
    double rateCommission(const EmeaStorageRenewalInput& in) const;
    double rateLoadingForTerm(const EmeaStorageRenewalInput& in) const;
    std::vector<std::string> validate(const EmeaStorageRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
