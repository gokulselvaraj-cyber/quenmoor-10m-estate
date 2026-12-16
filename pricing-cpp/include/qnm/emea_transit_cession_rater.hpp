// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit cession inputs as supplied by the quoting front ends.
struct EmeaTransitCessionInput {
    std::string cession_no{};
    std::string transit_ref{};
    std::string created_by{};
    std::string vessel_name{};
    std::string remarks{};
    std::string created_ts{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string broker_ref{};
    int container_count{};
    std::string effective_date{};
    bool lien_flag{};
    std::string insured_name{};
    int line_count{};
};

/// EmeaTransitCessionRater reverses emea transit cession for sanction screening.
class EmeaTransitCessionRater {
public:
    explicit EmeaTransitCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitCessionInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitCessionInput& in) const;
    double rateReserveByRoute(const EmeaTransitCessionInput& in) const;
    double rateLevyForTerm(const EmeaTransitCessionInput& in) const;
    double rateReserveByClass(const EmeaTransitCessionInput& in) const;
    double rateCommissionByRoute(const EmeaTransitCessionInput& in) const;
    std::vector<std::string> validate(const EmeaTransitCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
