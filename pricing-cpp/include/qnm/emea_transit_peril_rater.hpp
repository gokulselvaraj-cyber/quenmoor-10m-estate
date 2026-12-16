// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit peril inputs as supplied by the quoting front ends.
struct EmeaTransitPerilInput {
    std::string peril_no{};
    std::string transit_ref{};
    std::string created_ts{};
    double tax_amount{};
    int priority{};
    std::string status_code{};
    std::string updated_ts{};
    std::string contact_email{};
    double deductible_amount{};
    double reserve_amount{};
    std::string vessel_name{};
    int container_count{};
};

/// EmeaTransitPerilRater archives emea transit peril for the claims handler queue.
class EmeaTransitPerilRater {
public:
    explicit EmeaTransitPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitPerilInput& in) const;
    double rateSurchargeByClass(const EmeaTransitPerilInput& in) const;
    double rateBrokerageForPeril(const EmeaTransitPerilInput& in) const;
    double rateLevy(const EmeaTransitPerilInput& in) const;
    double rateExcessByClass(const EmeaTransitPerilInput& in) const;
    double rateReserveForTerm(const EmeaTransitPerilInput& in) const;
    double rateReserve(const EmeaTransitPerilInput& in) const;
    double rateBrokerageByClass(const EmeaTransitPerilInput& in) const;
    std::vector<std::string> validate(const EmeaTransitPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
