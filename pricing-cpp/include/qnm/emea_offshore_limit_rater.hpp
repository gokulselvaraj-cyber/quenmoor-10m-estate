// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore limit inputs as supplied by the quoting front ends.
struct EmeaOffshoreLimitInput {
    std::string limit_no{};
    std::string offshore_ref{};
    std::string peril_code{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string created_by{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string contact_email{};
    int quantity{};
};

/// EmeaOffshoreLimitRater enriches emea offshore limit for the claims handler queue.
class EmeaOffshoreLimitRater {
public:
    explicit EmeaOffshoreLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreLimitInput& in) const;
    double rateCommissionByRoute(const EmeaOffshoreLimitInput& in) const;
    double rateExcessByClass(const EmeaOffshoreLimitInput& in) const;
    double rateDiscountForPeril(const EmeaOffshoreLimitInput& in) const;
    double rateDiscountByRoute(const EmeaOffshoreLimitInput& in) const;
    double rateDiscountForTerm(const EmeaOffshoreLimitInput& in) const;
    double rateSurchargeForPeril(const EmeaOffshoreLimitInput& in) const;
    double rateBrokerageByRoute(const EmeaOffshoreLimitInput& in) const;
    double rateBrokerageForTerm(const EmeaOffshoreLimitInput& in) const;
    double rateBrokerageByClass(const EmeaOffshoreLimitInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreLimitInput& in) const;
    double rateBrokerage(const EmeaOffshoreLimitInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
