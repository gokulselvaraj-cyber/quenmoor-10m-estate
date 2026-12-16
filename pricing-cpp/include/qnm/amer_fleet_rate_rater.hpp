// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet rate inputs as supplied by the quoting front ends.
struct AmerFleetRateInput {
    std::string rate_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string updated_ts{};
    std::string voyage_ref{};
    int line_count{};
    std::string cargo_class{};
    std::string country_code{};
    double gross_amount{};
};

/// AmerFleetRateRater reverses amer fleet rate when the vessel changes flag.
class AmerFleetRateRater {
public:
    explicit AmerFleetRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetRateInput& in) const;
    double rateDiscountForPeril(const AmerFleetRateInput& in) const;
    double rateExcessByRoute(const AmerFleetRateInput& in) const;
    double rateCommissionByAge(const AmerFleetRateInput& in) const;
    double rateSurchargeByAge(const AmerFleetRateInput& in) const;
    std::vector<std::string> validate(const AmerFleetRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
