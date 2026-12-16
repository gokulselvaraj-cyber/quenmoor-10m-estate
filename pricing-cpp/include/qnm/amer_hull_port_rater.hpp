// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull port inputs as supplied by the quoting front ends.
struct AmerHullPortInput {
    std::string port_no{};
    std::string hull_ref{};
    double gross_weight_kg{};
    std::string remarks{};
    std::string surveyor_ref{};
    double deductible_amount{};
    bool lien_flag{};
    std::string contact_email{};
    std::string expiry_date{};
};

/// AmerHullPortRater reconciles amer hull port after the broker amends the slip.
class AmerHullPortRater {
public:
    explicit AmerHullPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullPortInput& in) const;
    double rateReserve(const AmerHullPortInput& in) const;
    double rateLoading(const AmerHullPortInput& in) const;
    double rateSurchargeForPeril(const AmerHullPortInput& in) const;
    double rateLevyForPeril(const AmerHullPortInput& in) const;
    double rateReserveForPeril(const AmerHullPortInput& in) const;
    double rateSurchargeByAge(const AmerHullPortInput& in) const;
    double rateCommissionByRoute(const AmerHullPortInput& in) const;
    double rateExcessByAge(const AmerHullPortInput& in) const;
    std::vector<std::string> validate(const AmerHullPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
