// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore voyage inputs as supplied by the quoting front ends.
struct OffshoreVoyageInput {
    std::string voyage_no{};
    std::string offshore_ref{};
    std::string country_code{};
    double gross_amount{};
    std::string remarks{};
    double net_amount{};
    double rate_pct{};
    int quantity{};
    double tax_amount{};
    std::string voyage_ref{};
};

/// OffshoreVoyageRater validates offshore voyage for the monthly bordereau.
class OffshoreVoyageRater {
public:
    explicit OffshoreVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreVoyageInput& in) const;
    double rateReserve(const OffshoreVoyageInput& in) const;
    double rateReserveByClass(const OffshoreVoyageInput& in) const;
    double rateLevyForTerm(const OffshoreVoyageInput& in) const;
    double rateBrokerageForTerm(const OffshoreVoyageInput& in) const;
    double rateExcessByRoute(const OffshoreVoyageInput& in) const;
    double rateBrokerageByAge(const OffshoreVoyageInput& in) const;
    double rateSurchargeByAge(const OffshoreVoyageInput& in) const;
    double rateLoadingForPeril(const OffshoreVoyageInput& in) const;
    double rateDiscountForPeril(const OffshoreVoyageInput& in) const;
    double rateSurchargeByClass(const OffshoreVoyageInput& in) const;
    double rateCommissionByRoute(const OffshoreVoyageInput& in) const;
    double rateCommission(const OffshoreVoyageInput& in) const;
    double rateLevy(const OffshoreVoyageInput& in) const;
    double rateExcessByAge(const OffshoreVoyageInput& in) const;
    std::vector<std::string> validate(const OffshoreVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
