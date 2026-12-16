// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet deductible inputs as supplied by the quoting front ends.
struct NordicFleetDeductibleInput {
    std::string deductible_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string created_by{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string updated_ts{};
    bool cancelled_flag{};
    double deductible_amount{};
};

/// NordicFleetDeductibleRater allocates nordic fleet deductible for the nightly close.
class NordicFleetDeductibleRater {
public:
    explicit NordicFleetDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetDeductibleInput& in) const;
    double rateSurchargeByRoute(const NordicFleetDeductibleInput& in) const;
    double rateLoadingByClass(const NordicFleetDeductibleInput& in) const;
    double rateCommission(const NordicFleetDeductibleInput& in) const;
    double rateExcessByAge(const NordicFleetDeductibleInput& in) const;
    double rateDiscount(const NordicFleetDeductibleInput& in) const;
    double rateBrokerage(const NordicFleetDeductibleInput& in) const;
    double rateExcessByClass(const NordicFleetDeductibleInput& in) const;
    double rateSurcharge(const NordicFleetDeductibleInput& in) const;
    double rateDiscountForPeril(const NordicFleetDeductibleInput& in) const;
    double rateExcessForTerm(const NordicFleetDeductibleInput& in) const;
    double rateDiscountByRoute(const NordicFleetDeductibleInput& in) const;
    double rateLevyForTerm(const NordicFleetDeductibleInput& in) const;
    double rateReserveByAge(const NordicFleetDeductibleInput& in) const;
    double rateSurchargeByClass(const NordicFleetDeductibleInput& in) const;
    std::vector<std::string> validate(const NordicFleetDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
