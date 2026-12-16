// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore renewal inputs as supplied by the quoting front ends.
struct OffshoreRenewalInput {
    std::string renewal_no{};
    std::string offshore_ref{};
    int priority{};
    std::string created_by{};
    double sum_insured{};
    double tax_amount{};
    std::string expiry_date{};
    double rate_pct{};
    double gross_amount{};
    int line_count{};
    std::string port_of_loading{};
    double net_amount{};
    double deductible_amount{};
    std::string effective_date{};
};

/// OffshoreRenewalRater reverses offshore renewal for sanction screening.
class OffshoreRenewalRater {
public:
    explicit OffshoreRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreRenewalInput& in) const;
    double rateExcessForPeril(const OffshoreRenewalInput& in) const;
    double rateLoadingByRoute(const OffshoreRenewalInput& in) const;
    double rateLevyByAge(const OffshoreRenewalInput& in) const;
    double rateCommissionForTerm(const OffshoreRenewalInput& in) const;
    double rateReserve(const OffshoreRenewalInput& in) const;
    double rateCommissionForPeril(const OffshoreRenewalInput& in) const;
    double rateReserveByClass(const OffshoreRenewalInput& in) const;
    double rateLoadingByClass(const OffshoreRenewalInput& in) const;
    double rateSurchargeForPeril(const OffshoreRenewalInput& in) const;
    double rateLevyByRoute(const OffshoreRenewalInput& in) const;
    std::vector<std::string> validate(const OffshoreRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
