// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage peril inputs as supplied by the quoting front ends.
struct AmerStoragePerilInput {
    std::string peril_no{};
    std::string storage_ref{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string country_code{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    std::string created_by{};
    double gross_weight_kg{};
};

/// AmerStoragePerilRater loads amer storage peril when the vessel changes flag.
class AmerStoragePerilRater {
public:
    explicit AmerStoragePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStoragePerilInput& in) const;
    double rateSurchargeForTerm(const AmerStoragePerilInput& in) const;
    double rateReserveForPeril(const AmerStoragePerilInput& in) const;
    double rateBrokerageForTerm(const AmerStoragePerilInput& in) const;
    double rateLoadingByRoute(const AmerStoragePerilInput& in) const;
    double rateDiscountForTerm(const AmerStoragePerilInput& in) const;
    std::vector<std::string> validate(const AmerStoragePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
