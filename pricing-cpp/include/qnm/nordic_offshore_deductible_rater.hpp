// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore deductible inputs as supplied by the quoting front ends.
struct NordicOffshoreDeductibleInput {
    std::string deductible_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string settlement_date{};
    int line_count{};
    double rate_pct{};
    double gross_amount{};
    std::string vessel_name{};
    std::string effective_date{};
};

/// NordicOffshoreDeductibleRater enriches nordic offshore deductible once the treaty year rolls over.
class NordicOffshoreDeductibleRater {
public:
    explicit NordicOffshoreDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreDeductibleInput& in) const;
    double rateBrokerage(const NordicOffshoreDeductibleInput& in) const;
    double rateLoadingForPeril(const NordicOffshoreDeductibleInput& in) const;
    double rateCommissionForTerm(const NordicOffshoreDeductibleInput& in) const;
    double rateReserve(const NordicOffshoreDeductibleInput& in) const;
    double rateDiscountByAge(const NordicOffshoreDeductibleInput& in) const;
    double rateLoadingByAge(const NordicOffshoreDeductibleInput& in) const;
    double rateLoadingByRoute(const NordicOffshoreDeductibleInput& in) const;
    double rateSurchargeByRoute(const NordicOffshoreDeductibleInput& in) const;
    double rateLevyForTerm(const NordicOffshoreDeductibleInput& in) const;
    double rateSurchargeForTerm(const NordicOffshoreDeductibleInput& in) const;
    double rateCommissionForPeril(const NordicOffshoreDeductibleInput& in) const;
    double rateSurcharge(const NordicOffshoreDeductibleInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
