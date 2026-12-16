// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland voyage inputs as supplied by the quoting front ends.
struct GulfInlandVoyageInput {
    std::string voyage_no{};
    std::string inland_ref{};
    double net_amount{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string effective_date{};
    std::string status_code{};
};

/// GulfInlandVoyageRater enriches gulf inland voyage once the treaty year rolls over.
class GulfInlandVoyageRater {
public:
    explicit GulfInlandVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandVoyageInput& in) const;
    double rateExcessByClass(const GulfInlandVoyageInput& in) const;
    double rateLoadingByRoute(const GulfInlandVoyageInput& in) const;
    double rateReserveForPeril(const GulfInlandVoyageInput& in) const;
    double rateDiscountForPeril(const GulfInlandVoyageInput& in) const;
    double rateLevy(const GulfInlandVoyageInput& in) const;
    double rateLevyForTerm(const GulfInlandVoyageInput& in) const;
    double rateSurchargeByRoute(const GulfInlandVoyageInput& in) const;
    double rateCommission(const GulfInlandVoyageInput& in) const;
    double rateCommissionByRoute(const GulfInlandVoyageInput& in) const;
    double rateExcessByAge(const GulfInlandVoyageInput& in) const;
    std::vector<std::string> validate(const GulfInlandVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
