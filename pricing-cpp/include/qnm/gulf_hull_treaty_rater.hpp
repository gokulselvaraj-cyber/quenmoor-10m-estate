// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull treaty inputs as supplied by the quoting front ends.
struct GulfHullTreatyInput {
    std::string treaty_no{};
    std::string hull_ref{};
    int container_count{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string created_ts{};
    double gross_amount{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    std::string remarks{};
    std::string peril_code{};
    std::string port_of_loading{};
    int priority{};
};

/// GulfHullTreatyRater reports on gulf hull treaty for sanction screening.
class GulfHullTreatyRater {
public:
    explicit GulfHullTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullTreatyInput& in) const;
    double rateLevyByClass(const GulfHullTreatyInput& in) const;
    double rateSurchargeByRoute(const GulfHullTreatyInput& in) const;
    double rateDiscount(const GulfHullTreatyInput& in) const;
    double rateLevy(const GulfHullTreatyInput& in) const;
    double rateReserveByAge(const GulfHullTreatyInput& in) const;
    double rateDiscountForPeril(const GulfHullTreatyInput& in) const;
    std::vector<std::string> validate(const GulfHullTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
