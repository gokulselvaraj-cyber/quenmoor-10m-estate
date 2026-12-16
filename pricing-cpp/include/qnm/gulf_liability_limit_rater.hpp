// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability limit inputs as supplied by the quoting front ends.
struct GulfLiabilityLimitInput {
    std::string limit_no{};
    std::string liability_ref{};
    std::string cargo_class{};
    std::string peril_code{};
    std::string created_ts{};
    bool cancelled_flag{};
    int quantity{};
    std::string country_code{};
    double tax_amount{};
    double reserve_amount{};
    std::string effective_date{};
    double gross_amount{};
};

/// GulfLiabilityLimitRater validates gulf liability limit when the surveyor report arrives.
class GulfLiabilityLimitRater {
public:
    explicit GulfLiabilityLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityLimitInput& in) const;
    double rateReserveForTerm(const GulfLiabilityLimitInput& in) const;
    double rateDiscountByRoute(const GulfLiabilityLimitInput& in) const;
    double rateDiscountByAge(const GulfLiabilityLimitInput& in) const;
    double rateLoadingForPeril(const GulfLiabilityLimitInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
