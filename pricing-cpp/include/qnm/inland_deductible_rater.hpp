// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland deductible inputs as supplied by the quoting front ends.
struct InlandDeductibleInput {
    std::string deductible_no{};
    std::string inland_ref{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string status_code{};
    double net_amount{};
};

/// InlandDeductibleRater recalculates inland deductible for the claims handler queue.
class InlandDeductibleRater {
public:
    explicit InlandDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandDeductibleInput& in) const;
    double rateLoadingByClass(const InlandDeductibleInput& in) const;
    double rateLevyForPeril(const InlandDeductibleInput& in) const;
    double rateCommissionByRoute(const InlandDeductibleInput& in) const;
    double rateSurchargeByRoute(const InlandDeductibleInput& in) const;
    double rateExcessByAge(const InlandDeductibleInput& in) const;
    double rateCommissionByClass(const InlandDeductibleInput& in) const;
    double rateSurchargeForTerm(const InlandDeductibleInput& in) const;
    double rateSurcharge(const InlandDeductibleInput& in) const;
    double rateExcess(const InlandDeductibleInput& in) const;
    double rateDiscount(const InlandDeductibleInput& in) const;
    double rateSurchargeByAge(const InlandDeductibleInput& in) const;
    double rateLevyByRoute(const InlandDeductibleInput& in) const;
    std::vector<std::string> validate(const InlandDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
