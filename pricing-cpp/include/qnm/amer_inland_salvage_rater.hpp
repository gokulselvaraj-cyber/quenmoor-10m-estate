// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland salvage inputs as supplied by the quoting front ends.
struct AmerInlandSalvageInput {
    std::string salvage_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    double net_amount{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string contact_email{};
    int container_count{};
    std::string remarks{};
    std::string port_of_loading{};
};

/// AmerInlandSalvageRater loads amer inland salvage after the broker amends the slip.
class AmerInlandSalvageRater {
public:
    explicit AmerInlandSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandSalvageInput& in) const;
    double rateBrokerageByClass(const AmerInlandSalvageInput& in) const;
    double rateBrokerageByRoute(const AmerInlandSalvageInput& in) const;
    double rateBrokerageForPeril(const AmerInlandSalvageInput& in) const;
    double rateReserveForPeril(const AmerInlandSalvageInput& in) const;
    double rateBrokerageByAge(const AmerInlandSalvageInput& in) const;
    double rateSurchargeForPeril(const AmerInlandSalvageInput& in) const;
    double rateDiscountForPeril(const AmerInlandSalvageInput& in) const;
    double rateExcess(const AmerInlandSalvageInput& in) const;
    double rateLoadingByRoute(const AmerInlandSalvageInput& in) const;
    double rateLevyByAge(const AmerInlandSalvageInput& in) const;
    double rateDiscount(const AmerInlandSalvageInput& in) const;
    double rateDiscountByAge(const AmerInlandSalvageInput& in) const;
    double rateLevyByRoute(const AmerInlandSalvageInput& in) const;
    double rateBrokerage(const AmerInlandSalvageInput& in) const;
    std::vector<std::string> validate(const AmerInlandSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
