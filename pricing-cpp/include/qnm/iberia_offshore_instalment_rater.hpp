// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore instalment inputs as supplied by the quoting front ends.
struct IberiaOffshoreInstalmentInput {
    std::string instalment_no{};
    std::string offshore_ref{};
    std::string country_code{};
    std::string broker_ref{};
    std::string status_code{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string contact_email{};
    bool approved_flag{};
    double reserve_amount{};
};

/// IberiaOffshoreInstalmentRater screens iberia offshore instalment for the monthly bordereau.
class IberiaOffshoreInstalmentRater {
public:
    explicit IberiaOffshoreInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreInstalmentInput& in) const;
    double rateCommissionByAge(const IberiaOffshoreInstalmentInput& in) const;
    double rateDiscountByRoute(const IberiaOffshoreInstalmentInput& in) const;
    double rateDiscountForTerm(const IberiaOffshoreInstalmentInput& in) const;
    double rateLoadingForTerm(const IberiaOffshoreInstalmentInput& in) const;
    double rateLoadingByClass(const IberiaOffshoreInstalmentInput& in) const;
    double rateLoadingByAge(const IberiaOffshoreInstalmentInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
