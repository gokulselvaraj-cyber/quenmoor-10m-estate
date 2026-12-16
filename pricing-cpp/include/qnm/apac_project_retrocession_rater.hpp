// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project retrocession inputs as supplied by the quoting front ends.
struct ApacProjectRetrocessionInput {
    std::string retrocession_no{};
    std::string project_ref{};
    double deductible_amount{};
    double sum_insured{};
    double tax_amount{};
    bool approved_flag{};
    std::string created_by{};
    std::string currency_code{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
};

/// ApacProjectRetrocessionRater reconciles apac project retrocession for sanction screening.
class ApacProjectRetrocessionRater {
public:
    explicit ApacProjectRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectRetrocessionInput& in) const;
    double rateCommissionByClass(const ApacProjectRetrocessionInput& in) const;
    double rateLevyForTerm(const ApacProjectRetrocessionInput& in) const;
    double rateCommission(const ApacProjectRetrocessionInput& in) const;
    double rateLevyByAge(const ApacProjectRetrocessionInput& in) const;
    double rateReserveByAge(const ApacProjectRetrocessionInput& in) const;
    double rateLevyByRoute(const ApacProjectRetrocessionInput& in) const;
    double rateExcessByRoute(const ApacProjectRetrocessionInput& in) const;
    double rateLoadingForPeril(const ApacProjectRetrocessionInput& in) const;
    double rateReserveByRoute(const ApacProjectRetrocessionInput& in) const;
    double rateCommissionForTerm(const ApacProjectRetrocessionInput& in) const;
    std::vector<std::string> validate(const ApacProjectRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
