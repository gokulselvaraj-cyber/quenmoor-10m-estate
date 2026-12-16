// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability commission inputs as supplied by the quoting front ends.
struct NordicLiabilityCommissionInput {
    std::string commission_no{};
    std::string liability_ref{};
    std::string remarks{};
    double sum_insured{};
    std::string settlement_date{};
    std::string peril_code{};
    int line_count{};
    std::string created_by{};
    std::string vessel_name{};
    std::string updated_ts{};
};

/// NordicLiabilityCommissionRater re-rates nordic liability commission after the broker amends the slip.
class NordicLiabilityCommissionRater {
public:
    explicit NordicLiabilityCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityCommissionInput& in) const;
    double rateLoading(const NordicLiabilityCommissionInput& in) const;
    double rateSurchargeForPeril(const NordicLiabilityCommissionInput& in) const;
    double rateBrokerage(const NordicLiabilityCommissionInput& in) const;
    double rateCommissionForPeril(const NordicLiabilityCommissionInput& in) const;
    double rateReserve(const NordicLiabilityCommissionInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
