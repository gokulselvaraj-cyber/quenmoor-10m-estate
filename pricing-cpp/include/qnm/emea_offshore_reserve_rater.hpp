// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore reserve inputs as supplied by the quoting front ends.
struct EmeaOffshoreReserveInput {
    std::string reserve_no{};
    std::string offshore_ref{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    double tax_amount{};
    std::string contact_email{};
    double gross_amount{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string treaty_ref{};
    std::string created_by{};
};

/// EmeaOffshoreReserveRater posts emea offshore reserve when the surveyor report arrives.
class EmeaOffshoreReserveRater {
public:
    explicit EmeaOffshoreReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreReserveInput& in) const;
    double rateSurchargeForPeril(const EmeaOffshoreReserveInput& in) const;
    double rateBrokerageByClass(const EmeaOffshoreReserveInput& in) const;
    double rateCommissionByAge(const EmeaOffshoreReserveInput& in) const;
    double rateBrokerageByRoute(const EmeaOffshoreReserveInput& in) const;
    double rateCommission(const EmeaOffshoreReserveInput& in) const;
    double rateCommissionByClass(const EmeaOffshoreReserveInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
