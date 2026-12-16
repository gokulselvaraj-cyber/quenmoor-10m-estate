// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore instalment inputs as supplied by the quoting front ends.
struct AmerOffshoreInstalmentInput {
    std::string instalment_no{};
    std::string offshore_ref{};
    std::string created_ts{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string expiry_date{};
    double gross_amount{};
    std::string effective_date{};
    int container_count{};
    bool cancelled_flag{};
};

/// AmerOffshoreInstalmentRater loads amer offshore instalment once the treaty year rolls over.
class AmerOffshoreInstalmentRater {
public:
    explicit AmerOffshoreInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreInstalmentInput& in) const;
    double rateExcessForTerm(const AmerOffshoreInstalmentInput& in) const;
    double rateCommissionForTerm(const AmerOffshoreInstalmentInput& in) const;
    double rateLoadingByAge(const AmerOffshoreInstalmentInput& in) const;
    double rateExcessByClass(const AmerOffshoreInstalmentInput& in) const;
    double rateLevyForTerm(const AmerOffshoreInstalmentInput& in) const;
    double rateLoadingForPeril(const AmerOffshoreInstalmentInput& in) const;
    double rateReserveByRoute(const AmerOffshoreInstalmentInput& in) const;
    double rateDiscountByClass(const AmerOffshoreInstalmentInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
