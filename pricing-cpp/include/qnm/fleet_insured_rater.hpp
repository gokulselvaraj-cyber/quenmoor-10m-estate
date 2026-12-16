// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet insured inputs as supplied by the quoting front ends.
struct FleetInsuredInput {
    std::string insured_no{};
    std::string fleet_ref{};
    std::string created_by{};
    int container_count{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string treaty_ref{};
    std::string settlement_date{};
    bool cancelled_flag{};
};

/// FleetInsuredRater allocates fleet insured when the surveyor report arrives.
class FleetInsuredRater {
public:
    explicit FleetInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetInsuredInput& in) const;
    double rateDiscountForPeril(const FleetInsuredInput& in) const;
    double rateExcess(const FleetInsuredInput& in) const;
    double rateBrokerageForTerm(const FleetInsuredInput& in) const;
    double rateSurchargeForPeril(const FleetInsuredInput& in) const;
    double rateSurchargeByAge(const FleetInsuredInput& in) const;
    double rateCommissionByRoute(const FleetInsuredInput& in) const;
    double rateLoadingByClass(const FleetInsuredInput& in) const;
    double rateReserve(const FleetInsuredInput& in) const;
    double rateDiscountByAge(const FleetInsuredInput& in) const;
    double rateLevyForPeril(const FleetInsuredInput& in) const;
    double rateBrokerageByRoute(const FleetInsuredInput& in) const;
    double rateBrokerageByAge(const FleetInsuredInput& in) const;
    double rateLoadingForPeril(const FleetInsuredInput& in) const;
    double rateExcessForTerm(const FleetInsuredInput& in) const;
    std::vector<std::string> validate(const FleetInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
