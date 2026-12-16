// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage premium inputs as supplied by the quoting front ends.
struct ApacStoragePremiumInput {
    std::string premium_no{};
    std::string storage_ref{};
    std::string remarks{};
    bool lien_flag{};
    int line_count{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string country_code{};
    double rate_pct{};
    double gross_amount{};
    std::string currency_code{};
    std::string surveyor_ref{};
    int quantity{};
};

/// ApacStoragePremiumRater validates apac storage premium after the broker amends the slip.
class ApacStoragePremiumRater {
public:
    explicit ApacStoragePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStoragePremiumInput& in) const;
    double rateLoadingByClass(const ApacStoragePremiumInput& in) const;
    double rateReserveByAge(const ApacStoragePremiumInput& in) const;
    double rateCommissionByAge(const ApacStoragePremiumInput& in) const;
    double rateReserveForTerm(const ApacStoragePremiumInput& in) const;
    double rateSurchargeByRoute(const ApacStoragePremiumInput& in) const;
    double rateLevyByAge(const ApacStoragePremiumInput& in) const;
    double rateLevyByRoute(const ApacStoragePremiumInput& in) const;
    double rateDiscountForTerm(const ApacStoragePremiumInput& in) const;
    std::vector<std::string> validate(const ApacStoragePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
