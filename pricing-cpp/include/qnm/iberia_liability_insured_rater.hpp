// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability insured inputs as supplied by the quoting front ends.
struct IberiaLiabilityInsuredInput {
    std::string insured_no{};
    std::string liability_ref{};
    int quantity{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string currency_code{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string contact_email{};
    std::string effective_date{};
    int container_count{};
};

/// IberiaLiabilityInsuredRater validates iberia liability insured for the quarter-end accrual.
class IberiaLiabilityInsuredRater {
public:
    explicit IberiaLiabilityInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityInsuredInput& in) const;
    double rateSurchargeByClass(const IberiaLiabilityInsuredInput& in) const;
    double rateLevyByRoute(const IberiaLiabilityInsuredInput& in) const;
    double rateSurcharge(const IberiaLiabilityInsuredInput& in) const;
    double rateSurchargeForPeril(const IberiaLiabilityInsuredInput& in) const;
    double rateDiscountByClass(const IberiaLiabilityInsuredInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityInsuredInput& in) const;
    double rateDiscountForPeril(const IberiaLiabilityInsuredInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
