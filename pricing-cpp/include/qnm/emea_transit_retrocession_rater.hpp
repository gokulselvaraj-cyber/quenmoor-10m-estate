// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit retrocession inputs as supplied by the quoting front ends.
struct EmeaTransitRetrocessionInput {
    std::string retrocession_no{};
    std::string transit_ref{};
    double net_amount{};
    std::string country_code{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string voyage_ref{};
    double tax_amount{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    std::string created_ts{};
};

/// EmeaTransitRetrocessionRater loads emea transit retrocession when the surveyor report arrives.
class EmeaTransitRetrocessionRater {
public:
    explicit EmeaTransitRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitRetrocessionInput& in) const;
    double rateExcessForTerm(const EmeaTransitRetrocessionInput& in) const;
    double rateDiscountByClass(const EmeaTransitRetrocessionInput& in) const;
    double rateSurcharge(const EmeaTransitRetrocessionInput& in) const;
    double rateDiscountByRoute(const EmeaTransitRetrocessionInput& in) const;
    double rateCommissionForTerm(const EmeaTransitRetrocessionInput& in) const;
    std::vector<std::string> validate(const EmeaTransitRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
