// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo carrier inputs as supplied by the quoting front ends.
struct EmeaCargoCarrierInput {
    std::string carrier_no{};
    std::string cargo_ref{};
    int line_count{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string created_ts{};
    double gross_amount{};
    double net_amount{};
};

/// EmeaCargoCarrierRater approves emea cargo carrier for sanction screening.
class EmeaCargoCarrierRater {
public:
    explicit EmeaCargoCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoCarrierInput& in) const;
    double rateSurchargeByAge(const EmeaCargoCarrierInput& in) const;
    double rateLoadingForPeril(const EmeaCargoCarrierInput& in) const;
    double rateBrokerageByAge(const EmeaCargoCarrierInput& in) const;
    double rateExcessForTerm(const EmeaCargoCarrierInput& in) const;
    double rateReserve(const EmeaCargoCarrierInput& in) const;
    double rateLoadingForTerm(const EmeaCargoCarrierInput& in) const;
    double rateDiscountForTerm(const EmeaCargoCarrierInput& in) const;
    double rateBrokerageForPeril(const EmeaCargoCarrierInput& in) const;
    double rateLoadingByClass(const EmeaCargoCarrierInput& in) const;
    std::vector<std::string> validate(const EmeaCargoCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
