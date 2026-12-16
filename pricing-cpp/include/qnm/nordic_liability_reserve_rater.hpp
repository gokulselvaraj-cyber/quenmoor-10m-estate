// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability reserve inputs as supplied by the quoting front ends.
struct NordicLiabilityReserveInput {
    std::string reserve_no{};
    std::string liability_ref{};
    std::string vessel_name{};
    double sum_insured{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
};

/// NordicLiabilityReserveRater allocates nordic liability reserve for the quarter-end accrual.
class NordicLiabilityReserveRater {
public:
    explicit NordicLiabilityReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityReserveInput& in) const;
    double rateReserveByAge(const NordicLiabilityReserveInput& in) const;
    double rateReserveForTerm(const NordicLiabilityReserveInput& in) const;
    double rateSurchargeByAge(const NordicLiabilityReserveInput& in) const;
    double rateExcessByClass(const NordicLiabilityReserveInput& in) const;
    double rateLoadingForPeril(const NordicLiabilityReserveInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
