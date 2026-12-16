// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit renewal inputs as supplied by the quoting front ends.
struct EmeaTransitRenewalInput {
    std::string renewal_no{};
    std::string transit_ref{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    int container_count{};
    std::string updated_ts{};
    std::string effective_date{};
    double deductible_amount{};
    std::string created_by{};
    std::string expiry_date{};
    std::string status_code{};
    int quantity{};
};

/// EmeaTransitRenewalRater reverses emea transit renewal for the claims handler queue.
class EmeaTransitRenewalRater {
public:
    explicit EmeaTransitRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitRenewalInput& in) const;
    double rateReserveForTerm(const EmeaTransitRenewalInput& in) const;
    double rateBrokerageByClass(const EmeaTransitRenewalInput& in) const;
    double rateReserveByRoute(const EmeaTransitRenewalInput& in) const;
    double rateDiscount(const EmeaTransitRenewalInput& in) const;
    double rateReserveByClass(const EmeaTransitRenewalInput& in) const;
    double rateLoading(const EmeaTransitRenewalInput& in) const;
    double rateLevyForPeril(const EmeaTransitRenewalInput& in) const;
    std::vector<std::string> validate(const EmeaTransitRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
