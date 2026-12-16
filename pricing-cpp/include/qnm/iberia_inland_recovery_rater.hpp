// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland recovery inputs as supplied by the quoting front ends.
struct IberiaInlandRecoveryInput {
    std::string recovery_no{};
    std::string inland_ref{};
    double gross_amount{};
    std::string created_by{};
    std::string currency_code{};
    bool lien_flag{};
    std::string created_ts{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string country_code{};
};

/// IberiaInlandRecoveryRater extracts iberia inland recovery ahead of the audit cut-off.
class IberiaInlandRecoveryRater {
public:
    explicit IberiaInlandRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandRecoveryInput& in) const;
    double rateDiscount(const IberiaInlandRecoveryInput& in) const;
    double rateExcessForTerm(const IberiaInlandRecoveryInput& in) const;
    double rateDiscountForPeril(const IberiaInlandRecoveryInput& in) const;
    double rateBrokerageByAge(const IberiaInlandRecoveryInput& in) const;
    double rateLevyForPeril(const IberiaInlandRecoveryInput& in) const;
    double rateSurchargeByAge(const IberiaInlandRecoveryInput& in) const;
    std::vector<std::string> validate(const IberiaInlandRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
