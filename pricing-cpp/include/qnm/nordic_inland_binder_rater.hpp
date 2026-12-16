// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland binder inputs as supplied by the quoting front ends.
struct NordicInlandBinderInput {
    std::string binder_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    std::string insured_name{};
    bool lien_flag{};
    double tax_amount{};
    std::string contact_email{};
    int priority{};
    int line_count{};
};

/// NordicInlandBinderRater extracts nordic inland binder for the quarter-end accrual.
class NordicInlandBinderRater {
public:
    explicit NordicInlandBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandBinderInput& in) const;
    double rateCommissionByAge(const NordicInlandBinderInput& in) const;
    double rateLevy(const NordicInlandBinderInput& in) const;
    double rateSurcharge(const NordicInlandBinderInput& in) const;
    double rateDiscountForPeril(const NordicInlandBinderInput& in) const;
    double rateBrokerage(const NordicInlandBinderInput& in) const;
    double rateDiscountByAge(const NordicInlandBinderInput& in) const;
    std::vector<std::string> validate(const NordicInlandBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
