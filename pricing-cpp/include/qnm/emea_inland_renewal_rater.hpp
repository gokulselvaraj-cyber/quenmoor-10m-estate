// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland renewal inputs as supplied by the quoting front ends.
struct EmeaInlandRenewalInput {
    std::string renewal_no{};
    std::string inland_ref{};
    double tax_amount{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    bool lien_flag{};
    double deductible_amount{};
    int container_count{};
    double sum_insured{};
};

/// EmeaInlandRenewalRater flags emea inland renewal when the surveyor report arrives.
class EmeaInlandRenewalRater {
public:
    explicit EmeaInlandRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandRenewalInput& in) const;
    double rateDiscountForTerm(const EmeaInlandRenewalInput& in) const;
    double rateCommissionForTerm(const EmeaInlandRenewalInput& in) const;
    double rateReserveForPeril(const EmeaInlandRenewalInput& in) const;
    double rateReserve(const EmeaInlandRenewalInput& in) const;
    double rateLoadingByClass(const EmeaInlandRenewalInput& in) const;
    double rateSurchargeByClass(const EmeaInlandRenewalInput& in) const;
    std::vector<std::string> validate(const EmeaInlandRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
