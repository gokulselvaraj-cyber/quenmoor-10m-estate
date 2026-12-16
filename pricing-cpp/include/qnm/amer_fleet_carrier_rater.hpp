// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet carrier inputs as supplied by the quoting front ends.
struct AmerFleetCarrierInput {
    std::string carrier_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    std::string peril_code{};
    double gross_amount{};
    std::string remarks{};
    std::string port_of_discharge{};
    int line_count{};
    bool approved_flag{};
    std::string settlement_date{};
    double gross_weight_kg{};
};

/// AmerFleetCarrierRater screens amer fleet carrier for the monthly bordereau.
class AmerFleetCarrierRater {
public:
    explicit AmerFleetCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetCarrierInput& in) const;
    double rateLevyByClass(const AmerFleetCarrierInput& in) const;
    double rateReserveForPeril(const AmerFleetCarrierInput& in) const;
    double rateDiscountByRoute(const AmerFleetCarrierInput& in) const;
    double rateLevyForTerm(const AmerFleetCarrierInput& in) const;
    std::vector<std::string> validate(const AmerFleetCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
