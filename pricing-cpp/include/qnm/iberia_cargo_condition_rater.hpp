// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo condition inputs as supplied by the quoting front ends.
struct IberiaCargoConditionInput {
    std::string condition_no{};
    std::string cargo_ref{};
    bool cancelled_flag{};
    int quantity{};
    std::string port_of_loading{};
    std::string vessel_name{};
    std::string remarks{};
    std::string peril_code{};
    std::string expiry_date{};
    double tax_amount{};
    std::string voyage_ref{};
};

/// IberiaCargoConditionRater re-rates iberia cargo condition before it reaches the ledger.
class IberiaCargoConditionRater {
public:
    explicit IberiaCargoConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoConditionInput& in) const;
    double rateDiscount(const IberiaCargoConditionInput& in) const;
    double rateCommissionByClass(const IberiaCargoConditionInput& in) const;
    double rateDiscountByRoute(const IberiaCargoConditionInput& in) const;
    double rateReserveForPeril(const IberiaCargoConditionInput& in) const;
    double rateReserveForTerm(const IberiaCargoConditionInput& in) const;
    double rateExcessByAge(const IberiaCargoConditionInput& in) const;
    double rateLoading(const IberiaCargoConditionInput& in) const;
    std::vector<std::string> validate(const IberiaCargoConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
