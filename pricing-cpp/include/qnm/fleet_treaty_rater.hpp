// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet treaty inputs as supplied by the quoting front ends.
struct FleetTreatyInput {
    std::string treaty_no{};
    std::string fleet_ref{};
    int priority{};
    std::string updated_ts{};
    std::string status_code{};
    double tax_amount{};
    std::string cargo_class{};
    bool lien_flag{};
    double reserve_amount{};
    std::string remarks{};
};

/// FleetTreatyRater re-rates fleet treaty for the monthly bordereau.
class FleetTreatyRater {
public:
    explicit FleetTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetTreatyInput& in) const;
    double rateLoading(const FleetTreatyInput& in) const;
    double rateDiscountForTerm(const FleetTreatyInput& in) const;
    double rateReserveForPeril(const FleetTreatyInput& in) const;
    double rateBrokerageByAge(const FleetTreatyInput& in) const;
    double rateLevyByRoute(const FleetTreatyInput& in) const;
    double rateBrokerageByRoute(const FleetTreatyInput& in) const;
    double rateLevyByAge(const FleetTreatyInput& in) const;
    double rateSurchargeByClass(const FleetTreatyInput& in) const;
    double rateBrokerageForTerm(const FleetTreatyInput& in) const;
    double rateSurchargeByRoute(const FleetTreatyInput& in) const;
    double rateExcessByAge(const FleetTreatyInput& in) const;
    double rateCommissionByAge(const FleetTreatyInput& in) const;
    double rateReserveByAge(const FleetTreatyInput& in) const;
    std::vector<std::string> validate(const FleetTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
