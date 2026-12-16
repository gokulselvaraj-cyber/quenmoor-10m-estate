// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland excess inputs as supplied by the quoting front ends.
struct GulfInlandExcessInput {
    std::string excess_no{};
    std::string inland_ref{};
    int priority{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string currency_code{};
    std::string port_of_loading{};
    int line_count{};
    std::string contact_email{};
};

/// GulfInlandExcessRater posts gulf inland excess for the claims handler queue.
class GulfInlandExcessRater {
public:
    explicit GulfInlandExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandExcessInput& in) const;
    double rateDiscountForTerm(const GulfInlandExcessInput& in) const;
    double rateLoadingForTerm(const GulfInlandExcessInput& in) const;
    double rateLevyForPeril(const GulfInlandExcessInput& in) const;
    double rateDiscountForPeril(const GulfInlandExcessInput& in) const;
    double rateReserveForPeril(const GulfInlandExcessInput& in) const;
    double rateLevyByClass(const GulfInlandExcessInput& in) const;
    double rateLevyForTerm(const GulfInlandExcessInput& in) const;
    double rateCommissionByClass(const GulfInlandExcessInput& in) const;
    double rateBrokerageByClass(const GulfInlandExcessInput& in) const;
    double rateLoadingByClass(const GulfInlandExcessInput& in) const;
    double rateReserveByClass(const GulfInlandExcessInput& in) const;
    double rateCommissionByRoute(const GulfInlandExcessInput& in) const;
    std::vector<std::string> validate(const GulfInlandExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
