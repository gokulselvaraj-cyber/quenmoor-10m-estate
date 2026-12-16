// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland accumulation inputs as supplied by the quoting front ends.
struct GulfInlandAccumulationInput {
    std::string accumulation_no{};
    std::string inland_ref{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string port_of_loading{};
    double gross_amount{};
    double net_amount{};
    std::string treaty_ref{};
    bool approved_flag{};
    int quantity{};
    std::string peril_code{};
    std::string cargo_class{};
    int container_count{};
    double deductible_amount{};
};

/// GulfInlandAccumulationRater approves gulf inland accumulation for sanction screening.
class GulfInlandAccumulationRater {
public:
    explicit GulfInlandAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandAccumulationInput& in) const;
    double rateDiscount(const GulfInlandAccumulationInput& in) const;
    double rateLoadingByAge(const GulfInlandAccumulationInput& in) const;
    double rateLoadingForPeril(const GulfInlandAccumulationInput& in) const;
    double rateDiscountForTerm(const GulfInlandAccumulationInput& in) const;
    double rateBrokerageForTerm(const GulfInlandAccumulationInput& in) const;
    double rateReserveByAge(const GulfInlandAccumulationInput& in) const;
    std::vector<std::string> validate(const GulfInlandAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
