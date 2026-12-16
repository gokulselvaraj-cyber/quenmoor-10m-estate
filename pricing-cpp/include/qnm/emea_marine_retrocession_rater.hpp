// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine retrocession inputs as supplied by the quoting front ends.
struct EmeaMarineRetrocessionInput {
    std::string retrocession_no{};
    std::string marine_ref{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string currency_code{};
    double gross_amount{};
    double rate_pct{};
};

/// EmeaMarineRetrocessionRater screens emea marine retrocession ahead of the audit cut-off.
class EmeaMarineRetrocessionRater {
public:
    explicit EmeaMarineRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineRetrocessionInput& in) const;
    double rateExcessByClass(const EmeaMarineRetrocessionInput& in) const;
    double rateLevyByClass(const EmeaMarineRetrocessionInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineRetrocessionInput& in) const;
    double rateSurchargeByAge(const EmeaMarineRetrocessionInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineRetrocessionInput& in) const;
    double rateReserveForPeril(const EmeaMarineRetrocessionInput& in) const;
    double rateCommissionByAge(const EmeaMarineRetrocessionInput& in) const;
    double rateLoading(const EmeaMarineRetrocessionInput& in) const;
    double rateBrokerageByAge(const EmeaMarineRetrocessionInput& in) const;
    std::vector<std::string> validate(const EmeaMarineRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
