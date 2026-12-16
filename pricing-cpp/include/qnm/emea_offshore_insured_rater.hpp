// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore insured inputs as supplied by the quoting front ends.
struct EmeaOffshoreInsuredInput {
    std::string insured_no{};
    std::string offshore_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string created_by{};
    double net_amount{};
    double rate_pct{};
    std::string vessel_name{};
};

/// EmeaOffshoreInsuredRater re-rates emea offshore insured for sanction screening.
class EmeaOffshoreInsuredRater {
public:
    explicit EmeaOffshoreInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreInsuredInput& in) const;
    double rateSurcharge(const EmeaOffshoreInsuredInput& in) const;
    double rateDiscountByRoute(const EmeaOffshoreInsuredInput& in) const;
    double rateBrokerage(const EmeaOffshoreInsuredInput& in) const;
    double rateExcessByRoute(const EmeaOffshoreInsuredInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
