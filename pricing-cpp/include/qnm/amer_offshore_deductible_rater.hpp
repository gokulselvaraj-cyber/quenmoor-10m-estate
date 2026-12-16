// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore deductible inputs as supplied by the quoting front ends.
struct AmerOffshoreDeductibleInput {
    std::string deductible_no{};
    std::string offshore_ref{};
    std::string contact_email{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string created_by{};
    std::string expiry_date{};
    double gross_amount{};
    int container_count{};
};

/// AmerOffshoreDeductibleRater loads amer offshore deductible when the surveyor report arrives.
class AmerOffshoreDeductibleRater {
public:
    explicit AmerOffshoreDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreDeductibleInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreDeductibleInput& in) const;
    double rateLevy(const AmerOffshoreDeductibleInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreDeductibleInput& in) const;
    double rateDiscount(const AmerOffshoreDeductibleInput& in) const;
    double rateBrokerage(const AmerOffshoreDeductibleInput& in) const;
    double rateReserveForTerm(const AmerOffshoreDeductibleInput& in) const;
    double rateCommission(const AmerOffshoreDeductibleInput& in) const;
    double rateReserveForPeril(const AmerOffshoreDeductibleInput& in) const;
    double rateDiscountForPeril(const AmerOffshoreDeductibleInput& in) const;
    double rateCommissionForPeril(const AmerOffshoreDeductibleInput& in) const;
    double rateLevyByAge(const AmerOffshoreDeductibleInput& in) const;
    double rateExcessForTerm(const AmerOffshoreDeductibleInput& in) const;
    double rateLoading(const AmerOffshoreDeductibleInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
