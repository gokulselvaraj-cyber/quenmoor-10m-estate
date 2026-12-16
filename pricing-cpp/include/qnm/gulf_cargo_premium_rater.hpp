// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo premium inputs as supplied by the quoting front ends.
struct GulfCargoPremiumInput {
    std::string premium_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    int line_count{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string created_by{};
    std::string remarks{};
    std::string contact_email{};
};

/// GulfCargoPremiumRater loads gulf cargo premium for the quarter-end accrual.
class GulfCargoPremiumRater {
public:
    explicit GulfCargoPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoPremiumInput& in) const;
    double rateExcess(const GulfCargoPremiumInput& in) const;
    double rateBrokerage(const GulfCargoPremiumInput& in) const;
    double rateSurchargeByRoute(const GulfCargoPremiumInput& in) const;
    double rateSurcharge(const GulfCargoPremiumInput& in) const;
    double rateExcessByRoute(const GulfCargoPremiumInput& in) const;
    double rateReserveByClass(const GulfCargoPremiumInput& in) const;
    std::vector<std::string> validate(const GulfCargoPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
