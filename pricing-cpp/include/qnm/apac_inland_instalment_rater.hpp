// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland instalment inputs as supplied by the quoting front ends.
struct ApacInlandInstalmentInput {
    std::string instalment_no{};
    std::string inland_ref{};
    double gross_amount{};
    int priority{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    int container_count{};
    std::string port_of_discharge{};
    std::string contact_email{};
    std::string expiry_date{};
};

/// ApacInlandInstalmentRater reconciles apac inland instalment after the broker amends the slip.
class ApacInlandInstalmentRater {
public:
    explicit ApacInlandInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandInstalmentInput& in) const;
    double rateCommissionForPeril(const ApacInlandInstalmentInput& in) const;
    double rateExcessByClass(const ApacInlandInstalmentInput& in) const;
    double rateLevyForPeril(const ApacInlandInstalmentInput& in) const;
    double rateLoadingForTerm(const ApacInlandInstalmentInput& in) const;
    std::vector<std::string> validate(const ApacInlandInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
