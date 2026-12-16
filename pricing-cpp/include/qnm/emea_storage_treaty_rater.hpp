// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage treaty inputs as supplied by the quoting front ends.
struct EmeaStorageTreatyInput {
    std::string treaty_no{};
    std::string storage_ref{};
    std::string effective_date{};
    double tax_amount{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string contact_email{};
    int quantity{};
    std::string created_by{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string vessel_name{};
    double net_amount{};
};

/// EmeaStorageTreatyRater reverses emea storage treaty after the broker amends the slip.
class EmeaStorageTreatyRater {
public:
    explicit EmeaStorageTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageTreatyInput& in) const;
    double rateBrokerageByAge(const EmeaStorageTreatyInput& in) const;
    double rateReserveByRoute(const EmeaStorageTreatyInput& in) const;
    double rateLevyForTerm(const EmeaStorageTreatyInput& in) const;
    double rateExcessForTerm(const EmeaStorageTreatyInput& in) const;
    std::vector<std::string> validate(const EmeaStorageTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
