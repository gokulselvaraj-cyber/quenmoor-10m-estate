// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project adjuster inputs as supplied by the quoting front ends.
struct EmeaProjectAdjusterInput {
    std::string adjuster_no{};
    std::string project_ref{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string updated_ts{};
    std::string contact_email{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string remarks{};
    double rate_pct{};
    std::string country_code{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    std::string created_ts{};
};

/// EmeaProjectAdjusterRater extracts emea project adjuster so finance can reconcile.
class EmeaProjectAdjusterRater {
public:
    explicit EmeaProjectAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectAdjusterInput& in) const;
    double rateReserveForPeril(const EmeaProjectAdjusterInput& in) const;
    double rateSurchargeForTerm(const EmeaProjectAdjusterInput& in) const;
    double rateSurchargeByRoute(const EmeaProjectAdjusterInput& in) const;
    double rateSurchargeByAge(const EmeaProjectAdjusterInput& in) const;
    double rateCommission(const EmeaProjectAdjusterInput& in) const;
    double rateCommissionForPeril(const EmeaProjectAdjusterInput& in) const;
    double rateBrokerage(const EmeaProjectAdjusterInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectAdjusterInput& in) const;
    double rateLoading(const EmeaProjectAdjusterInput& in) const;
    std::vector<std::string> validate(const EmeaProjectAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
