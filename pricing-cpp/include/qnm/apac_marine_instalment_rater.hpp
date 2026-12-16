// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine instalment inputs as supplied by the quoting front ends.
struct ApacMarineInstalmentInput {
    std::string instalment_no{};
    std::string marine_ref{};
    double rate_pct{};
    std::string contact_email{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string vessel_name{};
    int quantity{};
    bool lien_flag{};
};

/// ApacMarineInstalmentRater enriches apac marine instalment after the broker amends the slip.
class ApacMarineInstalmentRater {
public:
    explicit ApacMarineInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineInstalmentInput& in) const;
    double rateBrokerageForPeril(const ApacMarineInstalmentInput& in) const;
    double rateLevyForPeril(const ApacMarineInstalmentInput& in) const;
    double rateCommissionForTerm(const ApacMarineInstalmentInput& in) const;
    double rateSurchargeByAge(const ApacMarineInstalmentInput& in) const;
    double rateReserve(const ApacMarineInstalmentInput& in) const;
    double rateLoadingForTerm(const ApacMarineInstalmentInput& in) const;
    double rateReserveForPeril(const ApacMarineInstalmentInput& in) const;
    double rateCommissionForPeril(const ApacMarineInstalmentInput& in) const;
    std::vector<std::string> validate(const ApacMarineInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
