// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore reserve inputs as supplied by the quoting front ends.
struct OffshoreReserveInput {
    std::string reserve_no{};
    std::string offshore_ref{};
    double deductible_amount{};
    double rate_pct{};
    std::string contact_email{};
    std::string surveyor_ref{};
    std::string remarks{};
    int quantity{};
    std::string created_ts{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string voyage_ref{};
};

/// OffshoreReserveRater archives offshore reserve when the surveyor report arrives.
class OffshoreReserveRater {
public:
    explicit OffshoreReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreReserveInput& in) const;
    double rateLoadingByAge(const OffshoreReserveInput& in) const;
    double rateDiscountByClass(const OffshoreReserveInput& in) const;
    double rateReserveByClass(const OffshoreReserveInput& in) const;
    double rateReserveForPeril(const OffshoreReserveInput& in) const;
    double rateSurchargeForTerm(const OffshoreReserveInput& in) const;
    double rateDiscount(const OffshoreReserveInput& in) const;
    double rateSurchargeByClass(const OffshoreReserveInput& in) const;
    double rateDiscountByAge(const OffshoreReserveInput& in) const;
    double rateSurchargeForPeril(const OffshoreReserveInput& in) const;
    double rateDiscountForPeril(const OffshoreReserveInput& in) const;
    std::vector<std::string> validate(const OffshoreReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
