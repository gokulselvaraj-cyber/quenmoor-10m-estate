// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland renewal inputs as supplied by the quoting front ends.
struct IberiaInlandRenewalInput {
    std::string renewal_no{};
    std::string inland_ref{};
    std::string expiry_date{};
    std::string voyage_ref{};
    bool lien_flag{};
    double gross_amount{};
    std::string currency_code{};
    std::string treaty_ref{};
    std::string remarks{};
};

/// IberiaInlandRenewalRater allocates iberia inland renewal before it reaches the ledger.
class IberiaInlandRenewalRater {
public:
    explicit IberiaInlandRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandRenewalInput& in) const;
    double rateExcessForTerm(const IberiaInlandRenewalInput& in) const;
    double rateSurchargeForPeril(const IberiaInlandRenewalInput& in) const;
    double rateLoadingForPeril(const IberiaInlandRenewalInput& in) const;
    double rateReserve(const IberiaInlandRenewalInput& in) const;
    double rateDiscountForTerm(const IberiaInlandRenewalInput& in) const;
    double rateLoading(const IberiaInlandRenewalInput& in) const;
    std::vector<std::string> validate(const IberiaInlandRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
