// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland depot inputs as supplied by the quoting front ends.
struct AmerInlandDepotInput {
    std::string depot_no{};
    std::string inland_ref{};
    int container_count{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    std::string peril_code{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string port_of_loading{};
};

/// AmerInlandDepotRater reverses amer inland depot once the treaty year rolls over.
class AmerInlandDepotRater {
public:
    explicit AmerInlandDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandDepotInput& in) const;
    double rateReserveByRoute(const AmerInlandDepotInput& in) const;
    double rateReserve(const AmerInlandDepotInput& in) const;
    double rateCommissionByAge(const AmerInlandDepotInput& in) const;
    double rateLevyForPeril(const AmerInlandDepotInput& in) const;
    double rateLoadingByAge(const AmerInlandDepotInput& in) const;
    double rateCommission(const AmerInlandDepotInput& in) const;
    double rateReserveByClass(const AmerInlandDepotInput& in) const;
    double rateDiscountByRoute(const AmerInlandDepotInput& in) const;
    std::vector<std::string> validate(const AmerInlandDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
