// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage allocation inputs as supplied by the quoting front ends.
struct EmeaStorageAllocationInput {
    std::string allocation_no{};
    std::string storage_ref{};
    std::string treaty_ref{};
    int priority{};
    double rate_pct{};
    std::string remarks{};
    std::string contact_email{};
    bool approved_flag{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string insured_name{};
    std::string port_of_discharge{};
    int line_count{};
};

/// EmeaStorageAllocationRater posts emea storage allocation for the monthly bordereau.
class EmeaStorageAllocationRater {
public:
    explicit EmeaStorageAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageAllocationInput& in) const;
    double rateLoadingByClass(const EmeaStorageAllocationInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageAllocationInput& in) const;
    double rateBrokerage(const EmeaStorageAllocationInput& in) const;
    double rateDiscountForTerm(const EmeaStorageAllocationInput& in) const;
    double rateBrokerageByClass(const EmeaStorageAllocationInput& in) const;
    double rateCommissionByClass(const EmeaStorageAllocationInput& in) const;
    double rateCommissionByRoute(const EmeaStorageAllocationInput& in) const;
    double rateReserveByAge(const EmeaStorageAllocationInput& in) const;
    double rateExcessByAge(const EmeaStorageAllocationInput& in) const;
    std::vector<std::string> validate(const EmeaStorageAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
