// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance carrier inputs as supplied by the quoting front ends.
struct EmeaReinsuranceCarrierInput {
    std::string carrier_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    double net_amount{};
    double reserve_amount{};
    std::string currency_code{};
    double gross_amount{};
    double rate_pct{};
    double deductible_amount{};
    std::string contact_email{};
    std::string status_code{};
    std::string voyage_ref{};
    int line_count{};
};

/// EmeaReinsuranceCarrierRater reports on emea reinsurance carrier after the broker amends the slip.
class EmeaReinsuranceCarrierRater {
public:
    explicit EmeaReinsuranceCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceCarrierInput& in) const;
    double rateDiscountForPeril(const EmeaReinsuranceCarrierInput& in) const;
    double rateBrokerageByAge(const EmeaReinsuranceCarrierInput& in) const;
    double rateDiscountByAge(const EmeaReinsuranceCarrierInput& in) const;
    double rateReserveByRoute(const EmeaReinsuranceCarrierInput& in) const;
    double rateReserveForPeril(const EmeaReinsuranceCarrierInput& in) const;
    double rateSurcharge(const EmeaReinsuranceCarrierInput& in) const;
    double rateSurchargeForTerm(const EmeaReinsuranceCarrierInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
