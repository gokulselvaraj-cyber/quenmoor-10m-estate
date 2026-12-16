// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance instalment inputs as supplied by the quoting front ends.
struct EmeaReinsuranceInstalmentInput {
    std::string instalment_no{};
    std::string reinsurance_ref{};
    double deductible_amount{};
    std::string insured_name{};
    std::string surveyor_ref{};
    std::string status_code{};
    double tax_amount{};
    int container_count{};
    double gross_amount{};
};

/// EmeaReinsuranceInstalmentRater enriches emea reinsurance instalment for sanction screening.
class EmeaReinsuranceInstalmentRater {
public:
    explicit EmeaReinsuranceInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceInstalmentInput& in) const;
    double rateBrokerageByRoute(const EmeaReinsuranceInstalmentInput& in) const;
    double rateBrokerageForPeril(const EmeaReinsuranceInstalmentInput& in) const;
    double rateLoading(const EmeaReinsuranceInstalmentInput& in) const;
    double rateSurchargeForTerm(const EmeaReinsuranceInstalmentInput& in) const;
    double rateBrokerage(const EmeaReinsuranceInstalmentInput& in) const;
    double rateReserveForPeril(const EmeaReinsuranceInstalmentInput& in) const;
    double rateReserveByRoute(const EmeaReinsuranceInstalmentInput& in) const;
    double rateLoadingByAge(const EmeaReinsuranceInstalmentInput& in) const;
    double rateLoadingByRoute(const EmeaReinsuranceInstalmentInput& in) const;
    double rateExcessByAge(const EmeaReinsuranceInstalmentInput& in) const;
    double rateReserve(const EmeaReinsuranceInstalmentInput& in) const;
    double rateSurchargeForPeril(const EmeaReinsuranceInstalmentInput& in) const;
    double rateExcessByClass(const EmeaReinsuranceInstalmentInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
