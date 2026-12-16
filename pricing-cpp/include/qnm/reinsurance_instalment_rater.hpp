// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance instalment inputs as supplied by the quoting front ends.
struct ReinsuranceInstalmentInput {
    std::string instalment_no{};
    std::string reinsurance_ref{};
    int container_count{};
    double deductible_amount{};
    bool lien_flag{};
    double tax_amount{};
    std::string contact_email{};
    std::string status_code{};
    std::string created_by{};
};

/// ReinsuranceInstalmentRater loads reinsurance instalment for the claims handler queue.
class ReinsuranceInstalmentRater {
public:
    explicit ReinsuranceInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceInstalmentInput& in) const;
    double rateLevyForPeril(const ReinsuranceInstalmentInput& in) const;
    double rateCommission(const ReinsuranceInstalmentInput& in) const;
    double rateLoadingForTerm(const ReinsuranceInstalmentInput& in) const;
    double rateSurcharge(const ReinsuranceInstalmentInput& in) const;
    double rateLevyByRoute(const ReinsuranceInstalmentInput& in) const;
    double rateSurchargeForTerm(const ReinsuranceInstalmentInput& in) const;
    double rateExcessForPeril(const ReinsuranceInstalmentInput& in) const;
    double rateLoadingByRoute(const ReinsuranceInstalmentInput& in) const;
    double rateCommissionByClass(const ReinsuranceInstalmentInput& in) const;
    double rateLoadingByAge(const ReinsuranceInstalmentInput& in) const;
    double rateExcessByClass(const ReinsuranceInstalmentInput& in) const;
    std::vector<std::string> validate(const ReinsuranceInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
