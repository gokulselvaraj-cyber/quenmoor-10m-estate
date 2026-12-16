// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo limit inputs as supplied by the quoting front ends.
struct AmerCargoLimitInput {
    std::string limit_no{};
    std::string cargo_ref{};
    std::string port_of_loading{};
    int line_count{};
    std::string contact_email{};
    std::string port_of_discharge{};
    int quantity{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string created_by{};
    std::string effective_date{};
    bool lien_flag{};
    std::string expiry_date{};
};

/// AmerCargoLimitRater posts amer cargo limit after the broker amends the slip.
class AmerCargoLimitRater {
public:
    explicit AmerCargoLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoLimitInput& in) const;
    double rateLevyForTerm(const AmerCargoLimitInput& in) const;
    double rateLoadingForPeril(const AmerCargoLimitInput& in) const;
    double rateCommissionForTerm(const AmerCargoLimitInput& in) const;
    double rateLevyByRoute(const AmerCargoLimitInput& in) const;
    double rateExcessForTerm(const AmerCargoLimitInput& in) const;
    double rateCommissionByRoute(const AmerCargoLimitInput& in) const;
    double rateSurchargeByAge(const AmerCargoLimitInput& in) const;
    double rateLoading(const AmerCargoLimitInput& in) const;
    double rateLoadingForTerm(const AmerCargoLimitInput& in) const;
    double rateDiscountByAge(const AmerCargoLimitInput& in) const;
    double rateExcessByAge(const AmerCargoLimitInput& in) const;
    std::vector<std::string> validate(const AmerCargoLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
