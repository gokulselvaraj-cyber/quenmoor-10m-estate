// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo settlement inputs as supplied by the quoting front ends.
struct EmeaCargoSettlementInput {
    std::string settlement_no{};
    std::string cargo_ref{};
    double gross_weight_kg{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string port_of_discharge{};
    std::string contact_email{};
    double gross_amount{};
    std::string created_ts{};
    std::string currency_code{};
    double deductible_amount{};
    std::string insured_name{};
    std::string cargo_class{};
};

/// EmeaCargoSettlementRater re-rates emea cargo settlement once the treaty year rolls over.
class EmeaCargoSettlementRater {
public:
    explicit EmeaCargoSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoSettlementInput& in) const;
    double rateReserveByClass(const EmeaCargoSettlementInput& in) const;
    double rateCommissionForPeril(const EmeaCargoSettlementInput& in) const;
    double rateExcess(const EmeaCargoSettlementInput& in) const;
    double rateLoadingByAge(const EmeaCargoSettlementInput& in) const;
    double rateLevyByAge(const EmeaCargoSettlementInput& in) const;
    double rateDiscountForTerm(const EmeaCargoSettlementInput& in) const;
    double rateCommission(const EmeaCargoSettlementInput& in) const;
    double rateCommissionByRoute(const EmeaCargoSettlementInput& in) const;
    double rateLevyByRoute(const EmeaCargoSettlementInput& in) const;
    double rateSurchargeForTerm(const EmeaCargoSettlementInput& in) const;
    double rateReserve(const EmeaCargoSettlementInput& in) const;
    std::vector<std::string> validate(const EmeaCargoSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
