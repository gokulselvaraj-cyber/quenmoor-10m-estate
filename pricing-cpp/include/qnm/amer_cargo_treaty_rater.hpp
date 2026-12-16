// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo treaty inputs as supplied by the quoting front ends.
struct AmerCargoTreatyInput {
    std::string treaty_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    double rate_pct{};
    double deductible_amount{};
    int quantity{};
    std::string remarks{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string vessel_name{};
    std::string contact_email{};
};

/// AmerCargoTreatyRater reverses amer cargo treaty when the vessel changes flag.
class AmerCargoTreatyRater {
public:
    explicit AmerCargoTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoTreatyInput& in) const;
    double rateCommissionForPeril(const AmerCargoTreatyInput& in) const;
    double rateReserveForTerm(const AmerCargoTreatyInput& in) const;
    double rateSurchargeForPeril(const AmerCargoTreatyInput& in) const;
    double rateLevyByClass(const AmerCargoTreatyInput& in) const;
    double rateCommissionForTerm(const AmerCargoTreatyInput& in) const;
    double rateDiscountByRoute(const AmerCargoTreatyInput& in) const;
    double rateExcessForTerm(const AmerCargoTreatyInput& in) const;
    double rateDiscountForPeril(const AmerCargoTreatyInput& in) const;
    double rateBrokerageByClass(const AmerCargoTreatyInput& in) const;
    std::vector<std::string> validate(const AmerCargoTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
