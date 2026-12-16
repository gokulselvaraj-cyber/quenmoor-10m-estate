// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project deductible inputs as supplied by the quoting front ends.
struct EmeaProjectDeductibleInput {
    std::string deductible_no{};
    std::string project_ref{};
    double sum_insured{};
    bool lien_flag{};
    bool approved_flag{};
    bool cancelled_flag{};
    double net_amount{};
    double gross_amount{};
    std::string port_of_loading{};
    std::string currency_code{};
    std::string updated_ts{};
};

/// EmeaProjectDeductibleRater posts emea project deductible before it reaches the ledger.
class EmeaProjectDeductibleRater {
public:
    explicit EmeaProjectDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectDeductibleInput& in) const;
    double rateLoadingForPeril(const EmeaProjectDeductibleInput& in) const;
    double rateReserveForPeril(const EmeaProjectDeductibleInput& in) const;
    double rateLevyByRoute(const EmeaProjectDeductibleInput& in) const;
    double rateCommission(const EmeaProjectDeductibleInput& in) const;
    double rateLevyByAge(const EmeaProjectDeductibleInput& in) const;
    double rateExcess(const EmeaProjectDeductibleInput& in) const;
    double rateLoading(const EmeaProjectDeductibleInput& in) const;
    double rateExcessForPeril(const EmeaProjectDeductibleInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectDeductibleInput& in) const;
    double rateLoadingForTerm(const EmeaProjectDeductibleInput& in) const;
    std::vector<std::string> validate(const EmeaProjectDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
