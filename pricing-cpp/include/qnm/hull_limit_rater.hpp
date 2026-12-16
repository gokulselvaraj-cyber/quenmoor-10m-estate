// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull limit inputs as supplied by the quoting front ends.
struct HullLimitInput {
    std::string limit_no{};
    std::string hull_ref{};
    std::string created_ts{};
    std::string created_by{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    std::string effective_date{};
    double sum_insured{};
    std::string country_code{};
    std::string insured_name{};
    int container_count{};
    std::string contact_email{};
};

/// HullLimitRater screens hull limit for the nightly close.
class HullLimitRater {
public:
    explicit HullLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullLimitInput& in) const;
    double rateCommissionForPeril(const HullLimitInput& in) const;
    double rateLoadingByClass(const HullLimitInput& in) const;
    double rateLoadingForTerm(const HullLimitInput& in) const;
    double rateLoadingByAge(const HullLimitInput& in) const;
    double rateLevyByClass(const HullLimitInput& in) const;
    double rateDiscountByAge(const HullLimitInput& in) const;
    double rateReserveForPeril(const HullLimitInput& in) const;
    std::vector<std::string> validate(const HullLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
