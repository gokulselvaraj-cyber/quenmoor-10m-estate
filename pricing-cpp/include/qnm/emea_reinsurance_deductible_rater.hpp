// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance deductible inputs as supplied by the quoting front ends.
struct EmeaReinsuranceDeductibleInput {
    std::string deductible_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    std::string vessel_name{};
    std::string peril_code{};
    std::string updated_ts{};
    std::string contact_email{};
    int line_count{};
    std::string port_of_loading{};
};

/// EmeaReinsuranceDeductibleRater reconciles emea reinsurance deductible so finance can reconcile.
class EmeaReinsuranceDeductibleRater {
public:
    explicit EmeaReinsuranceDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceDeductibleInput& in) const;
    double rateExcessForTerm(const EmeaReinsuranceDeductibleInput& in) const;
    double rateBrokerageByAge(const EmeaReinsuranceDeductibleInput& in) const;
    double rateLevyForPeril(const EmeaReinsuranceDeductibleInput& in) const;
    double rateLevyByClass(const EmeaReinsuranceDeductibleInput& in) const;
    double rateLoadingByAge(const EmeaReinsuranceDeductibleInput& in) const;
    double rateLoadingByRoute(const EmeaReinsuranceDeductibleInput& in) const;
    double rateSurchargeForPeril(const EmeaReinsuranceDeductibleInput& in) const;
    double rateLevyByRoute(const EmeaReinsuranceDeductibleInput& in) const;
    double rateExcessForPeril(const EmeaReinsuranceDeductibleInput& in) const;
    double rateLoadingByClass(const EmeaReinsuranceDeductibleInput& in) const;
    double rateDiscountByAge(const EmeaReinsuranceDeductibleInput& in) const;
    double rateSurchargeForTerm(const EmeaReinsuranceDeductibleInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
