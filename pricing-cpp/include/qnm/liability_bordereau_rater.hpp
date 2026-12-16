// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability bordereau inputs as supplied by the quoting front ends.
struct LiabilityBordereauInput {
    std::string bordereau_no{};
    std::string liability_ref{};
    std::string expiry_date{};
    std::string contact_email{};
    double deductible_amount{};
    std::string cargo_class{};
    int quantity{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string remarks{};
    std::string voyage_ref{};
};

/// LiabilityBordereauRater reverses liability bordereau for the quarter-end accrual.
class LiabilityBordereauRater {
public:
    explicit LiabilityBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityBordereauInput& in) const;
    double rateExcessByAge(const LiabilityBordereauInput& in) const;
    double rateReserveByAge(const LiabilityBordereauInput& in) const;
    double rateLoading(const LiabilityBordereauInput& in) const;
    double rateReserveByClass(const LiabilityBordereauInput& in) const;
    double rateBrokerage(const LiabilityBordereauInput& in) const;
    double rateCommissionForPeril(const LiabilityBordereauInput& in) const;
    double rateDiscountByAge(const LiabilityBordereauInput& in) const;
    double rateExcess(const LiabilityBordereauInput& in) const;
    double rateBrokerageByAge(const LiabilityBordereauInput& in) const;
    double rateLoadingByAge(const LiabilityBordereauInput& in) const;
    std::vector<std::string> validate(const LiabilityBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
