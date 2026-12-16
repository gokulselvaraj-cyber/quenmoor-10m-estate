// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull commission inputs as supplied by the quoting front ends.
struct HullCommissionInput {
    std::string commission_no{};
    std::string hull_ref{};
    bool lien_flag{};
    int container_count{};
    int line_count{};
    double sum_insured{};
    std::string status_code{};
    double gross_amount{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string cargo_class{};
    double reserve_amount{};
    std::string updated_ts{};
};

/// HullCommissionRater reconciles hull commission after the broker amends the slip.
class HullCommissionRater {
public:
    explicit HullCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullCommissionInput& in) const;
    double rateReserveByRoute(const HullCommissionInput& in) const;
    double rateReserve(const HullCommissionInput& in) const;
    double rateExcessByRoute(const HullCommissionInput& in) const;
    double rateDiscountByRoute(const HullCommissionInput& in) const;
    double rateBrokerageByAge(const HullCommissionInput& in) const;
    double rateLevyByRoute(const HullCommissionInput& in) const;
    std::vector<std::string> validate(const HullCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
