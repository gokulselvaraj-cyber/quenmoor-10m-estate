// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet treaty inputs as supplied by the quoting front ends.
struct EmeaFleetTreatyInput {
    std::string treaty_no{};
    std::string fleet_ref{};
    std::string updated_ts{};
    std::string vessel_name{};
    std::string country_code{};
    std::string currency_code{};
    std::string cargo_class{};
    double net_amount{};
    int quantity{};
    double sum_insured{};
    std::string remarks{};
    bool cancelled_flag{};
    std::string created_ts{};
};

/// EmeaFleetTreatyRater reverses emea fleet treaty when the surveyor report arrives.
class EmeaFleetTreatyRater {
public:
    explicit EmeaFleetTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetTreatyInput& in) const;
    double rateCommissionForPeril(const EmeaFleetTreatyInput& in) const;
    double rateDiscount(const EmeaFleetTreatyInput& in) const;
    double rateSurchargeByClass(const EmeaFleetTreatyInput& in) const;
    double rateSurchargeForTerm(const EmeaFleetTreatyInput& in) const;
    double rateLevyByClass(const EmeaFleetTreatyInput& in) const;
    double rateLoadingByAge(const EmeaFleetTreatyInput& in) const;
    double rateExcessByRoute(const EmeaFleetTreatyInput& in) const;
    std::vector<std::string> validate(const EmeaFleetTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
