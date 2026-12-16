// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability reserve inputs as supplied by the quoting front ends.
struct IberiaLiabilityReserveInput {
    std::string reserve_no{};
    std::string liability_ref{};
    double deductible_amount{};
    std::string updated_ts{};
    std::string country_code{};
    std::string remarks{};
    std::string broker_ref{};
    int container_count{};
    double net_amount{};
    std::string effective_date{};
};

/// IberiaLiabilityReserveRater reports on iberia liability reserve for the monthly bordereau.
class IberiaLiabilityReserveRater {
public:
    explicit IberiaLiabilityReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityReserveInput& in) const;
    double rateCommissionByAge(const IberiaLiabilityReserveInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityReserveInput& in) const;
    double rateDiscountForTerm(const IberiaLiabilityReserveInput& in) const;
    double rateBrokerageForTerm(const IberiaLiabilityReserveInput& in) const;
    double rateBrokerage(const IberiaLiabilityReserveInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
