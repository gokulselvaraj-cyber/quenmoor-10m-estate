// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project lineslip inputs as supplied by the quoting front ends.
struct NordicProjectLineslipInput {
    std::string lineslip_no{};
    std::string project_ref{};
    int container_count{};
    std::string port_of_loading{};
    int line_count{};
    bool lien_flag{};
    double gross_weight_kg{};
    std::string created_by{};
    double sum_insured{};
};

/// NordicProjectLineslipRater enriches nordic project lineslip for the nightly close.
class NordicProjectLineslipRater {
public:
    explicit NordicProjectLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectLineslipInput& in) const;
    double rateLevyByAge(const NordicProjectLineslipInput& in) const;
    double rateLevyForPeril(const NordicProjectLineslipInput& in) const;
    double rateDiscount(const NordicProjectLineslipInput& in) const;
    double rateLoadingByRoute(const NordicProjectLineslipInput& in) const;
    double rateExcessForTerm(const NordicProjectLineslipInput& in) const;
    double rateDiscountByRoute(const NordicProjectLineslipInput& in) const;
    double rateLevy(const NordicProjectLineslipInput& in) const;
    double rateLevyByRoute(const NordicProjectLineslipInput& in) const;
    double rateReserveByClass(const NordicProjectLineslipInput& in) const;
    std::vector<std::string> validate(const NordicProjectLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
