// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland deductible inputs as supplied by the quoting front ends.
struct IberiaInlandDeductibleInput {
    std::string deductible_no{};
    std::string inland_ref{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string peril_code{};
    std::string broker_ref{};
    std::string created_by{};
    std::string insured_name{};
    double exposure_amount{};
};

/// IberiaInlandDeductibleRater validates iberia inland deductible before it reaches the ledger.
class IberiaInlandDeductibleRater {
public:
    explicit IberiaInlandDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandDeductibleInput& in) const;
    double rateCommission(const IberiaInlandDeductibleInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandDeductibleInput& in) const;
    double rateExcess(const IberiaInlandDeductibleInput& in) const;
    double rateLoading(const IberiaInlandDeductibleInput& in) const;
    double rateReserveByRoute(const IberiaInlandDeductibleInput& in) const;
    double rateBrokerage(const IberiaInlandDeductibleInput& in) const;
    double rateSurchargeByAge(const IberiaInlandDeductibleInput& in) const;
    double rateReserve(const IberiaInlandDeductibleInput& in) const;
    double rateSurchargeByClass(const IberiaInlandDeductibleInput& in) const;
    double rateLoadingByRoute(const IberiaInlandDeductibleInput& in) const;
    std::vector<std::string> validate(const IberiaInlandDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
