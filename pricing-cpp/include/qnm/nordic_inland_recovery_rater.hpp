// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland recovery inputs as supplied by the quoting front ends.
struct NordicInlandRecoveryInput {
    std::string recovery_no{};
    std::string inland_ref{};
    std::string settlement_date{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string cargo_class{};
    bool lien_flag{};
    std::string created_by{};
    double rate_pct{};
};

/// NordicInlandRecoveryRater re-rates nordic inland recovery for sanction screening.
class NordicInlandRecoveryRater {
public:
    explicit NordicInlandRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandRecoveryInput& in) const;
    double rateSurchargeByAge(const NordicInlandRecoveryInput& in) const;
    double rateLoadingByClass(const NordicInlandRecoveryInput& in) const;
    double rateCommissionByAge(const NordicInlandRecoveryInput& in) const;
    double rateLoading(const NordicInlandRecoveryInput& in) const;
    double rateDiscountForTerm(const NordicInlandRecoveryInput& in) const;
    double rateSurcharge(const NordicInlandRecoveryInput& in) const;
    double rateExcessByAge(const NordicInlandRecoveryInput& in) const;
    double rateLoadingForPeril(const NordicInlandRecoveryInput& in) const;
    double rateCommissionForPeril(const NordicInlandRecoveryInput& in) const;
    std::vector<std::string> validate(const NordicInlandRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
