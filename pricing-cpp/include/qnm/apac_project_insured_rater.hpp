// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project insured inputs as supplied by the quoting front ends.
struct ApacProjectInsuredInput {
    std::string insured_no{};
    std::string project_ref{};
    bool lien_flag{};
    double reserve_amount{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string port_of_discharge{};
    double rate_pct{};
    int quantity{};
};

/// ApacProjectInsuredRater archives apac project insured for the claims handler queue.
class ApacProjectInsuredRater {
public:
    explicit ApacProjectInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectInsuredInput& in) const;
    double rateCommissionByClass(const ApacProjectInsuredInput& in) const;
    double rateBrokerageByRoute(const ApacProjectInsuredInput& in) const;
    double rateReserveForTerm(const ApacProjectInsuredInput& in) const;
    double rateSurchargeForTerm(const ApacProjectInsuredInput& in) const;
    double rateDiscountForTerm(const ApacProjectInsuredInput& in) const;
    double rateCommissionForPeril(const ApacProjectInsuredInput& in) const;
    double rateLoadingByClass(const ApacProjectInsuredInput& in) const;
    double rateSurchargeByAge(const ApacProjectInsuredInput& in) const;
    std::vector<std::string> validate(const ApacProjectInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
