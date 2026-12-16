// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project renewal inputs as supplied by the quoting front ends.
struct EmeaProjectRenewalInput {
    std::string renewal_no{};
    std::string project_ref{};
    std::string status_code{};
    int priority{};
    double sum_insured{};
    std::string expiry_date{};
    int container_count{};
    std::string treaty_ref{};
    bool lien_flag{};
    bool approved_flag{};
    std::string created_ts{};
    double deductible_amount{};
    double reserve_amount{};
};

/// EmeaProjectRenewalRater extracts emea project renewal for sanction screening.
class EmeaProjectRenewalRater {
public:
    explicit EmeaProjectRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectRenewalInput& in) const;
    double rateLoadingForPeril(const EmeaProjectRenewalInput& in) const;
    double rateReserve(const EmeaProjectRenewalInput& in) const;
    double rateExcessByAge(const EmeaProjectRenewalInput& in) const;
    double rateSurcharge(const EmeaProjectRenewalInput& in) const;
    double rateLoadingByRoute(const EmeaProjectRenewalInput& in) const;
    std::vector<std::string> validate(const EmeaProjectRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
