// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore deductible inputs as supplied by the quoting front ends.
struct OffshoreDeductibleInput {
    std::string deductible_no{};
    std::string offshore_ref{};
    double sum_insured{};
    std::string settlement_date{};
    double gross_amount{};
    bool cancelled_flag{};
    int line_count{};
    std::string surveyor_ref{};
    double reserve_amount{};
    int container_count{};
    std::string cargo_class{};
    std::string effective_date{};
    std::string currency_code{};
};

/// OffshoreDeductibleRater enriches offshore deductible once the treaty year rolls over.
class OffshoreDeductibleRater {
public:
    explicit OffshoreDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreDeductibleInput& in) const;
    double rateCommissionForPeril(const OffshoreDeductibleInput& in) const;
    double rateLevyByAge(const OffshoreDeductibleInput& in) const;
    double rateExcessForTerm(const OffshoreDeductibleInput& in) const;
    double rateBrokerageByAge(const OffshoreDeductibleInput& in) const;
    double rateReserveByAge(const OffshoreDeductibleInput& in) const;
    double rateLevyByRoute(const OffshoreDeductibleInput& in) const;
    double rateDiscountByClass(const OffshoreDeductibleInput& in) const;
    double rateLevyForTerm(const OffshoreDeductibleInput& in) const;
    std::vector<std::string> validate(const OffshoreDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
