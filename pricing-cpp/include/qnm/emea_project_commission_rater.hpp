// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project commission inputs as supplied by the quoting front ends.
struct EmeaProjectCommissionInput {
    std::string commission_no{};
    std::string project_ref{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    double deductible_amount{};
    bool lien_flag{};
    std::string settlement_date{};
};

/// EmeaProjectCommissionRater allocates emea project commission when the vessel changes flag.
class EmeaProjectCommissionRater {
public:
    explicit EmeaProjectCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectCommissionInput& in) const;
    double rateCommissionByClass(const EmeaProjectCommissionInput& in) const;
    double rateDiscountByClass(const EmeaProjectCommissionInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectCommissionInput& in) const;
    double rateBrokerageByAge(const EmeaProjectCommissionInput& in) const;
    double rateDiscountByAge(const EmeaProjectCommissionInput& in) const;
    double rateExcessForTerm(const EmeaProjectCommissionInput& in) const;
    std::vector<std::string> validate(const EmeaProjectCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
