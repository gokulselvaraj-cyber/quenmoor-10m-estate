// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland reserve inputs as supplied by the quoting front ends.
struct EmeaInlandReserveInput {
    std::string reserve_no{};
    std::string inland_ref{};
    double reserve_amount{};
    double tax_amount{};
    std::string cargo_class{};
    std::string settlement_date{};
    std::string voyage_ref{};
    std::string peril_code{};
    double rate_pct{};
    std::string remarks{};
    std::string contact_email{};
};

/// EmeaInlandReserveRater extracts emea inland reserve once the treaty year rolls over.
class EmeaInlandReserveRater {
public:
    explicit EmeaInlandReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandReserveInput& in) const;
    double rateSurchargeByClass(const EmeaInlandReserveInput& in) const;
    double rateLevyByAge(const EmeaInlandReserveInput& in) const;
    double rateLoadingByAge(const EmeaInlandReserveInput& in) const;
    double rateBrokerageForPeril(const EmeaInlandReserveInput& in) const;
    double rateSurcharge(const EmeaInlandReserveInput& in) const;
    double rateSurchargeByRoute(const EmeaInlandReserveInput& in) const;
    double rateExcessByAge(const EmeaInlandReserveInput& in) const;
    std::vector<std::string> validate(const EmeaInlandReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
