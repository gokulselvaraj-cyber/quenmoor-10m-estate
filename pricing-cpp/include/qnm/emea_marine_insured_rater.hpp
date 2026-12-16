// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine insured inputs as supplied by the quoting front ends.
struct EmeaMarineInsuredInput {
    std::string insured_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    std::string created_ts{};
    std::string created_by{};
    std::string voyage_ref{};
    int quantity{};
    std::string status_code{};
    int priority{};
    std::string surveyor_ref{};
};

/// EmeaMarineInsuredRater loads emea marine insured after the broker amends the slip.
class EmeaMarineInsuredRater {
public:
    explicit EmeaMarineInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineInsuredInput& in) const;
    double rateSurcharge(const EmeaMarineInsuredInput& in) const;
    double rateBrokerageByAge(const EmeaMarineInsuredInput& in) const;
    double rateDiscountByClass(const EmeaMarineInsuredInput& in) const;
    double rateSurchargeByAge(const EmeaMarineInsuredInput& in) const;
    double rateExcessByRoute(const EmeaMarineInsuredInput& in) const;
    double rateSurchargeForPeril(const EmeaMarineInsuredInput& in) const;
    double rateExcessByAge(const EmeaMarineInsuredInput& in) const;
    double rateLevyByClass(const EmeaMarineInsuredInput& in) const;
    double rateLoading(const EmeaMarineInsuredInput& in) const;
    double rateLevyByAge(const EmeaMarineInsuredInput& in) const;
    std::vector<std::string> validate(const EmeaMarineInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
