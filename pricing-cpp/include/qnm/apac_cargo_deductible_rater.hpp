// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo deductible inputs as supplied by the quoting front ends.
struct ApacCargoDeductibleInput {
    std::string deductible_no{};
    std::string cargo_ref{};
    int quantity{};
    bool lien_flag{};
    std::string surveyor_ref{};
    double tax_amount{};
    double net_amount{};
    std::string country_code{};
    std::string effective_date{};
};

/// ApacCargoDeductibleRater reports on apac cargo deductible when the surveyor report arrives.
class ApacCargoDeductibleRater {
public:
    explicit ApacCargoDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoDeductibleInput& in) const;
    double rateLoading(const ApacCargoDeductibleInput& in) const;
    double rateSurchargeByAge(const ApacCargoDeductibleInput& in) const;
    double rateReserveByAge(const ApacCargoDeductibleInput& in) const;
    double rateCommissionForTerm(const ApacCargoDeductibleInput& in) const;
    double rateReserveForPeril(const ApacCargoDeductibleInput& in) const;
    double rateSurcharge(const ApacCargoDeductibleInput& in) const;
    double rateBrokerageForTerm(const ApacCargoDeductibleInput& in) const;
    double rateExcessByClass(const ApacCargoDeductibleInput& in) const;
    double rateReserveByClass(const ApacCargoDeductibleInput& in) const;
    double rateCommissionByRoute(const ApacCargoDeductibleInput& in) const;
    double rateLevyForTerm(const ApacCargoDeductibleInput& in) const;
    std::vector<std::string> validate(const ApacCargoDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
