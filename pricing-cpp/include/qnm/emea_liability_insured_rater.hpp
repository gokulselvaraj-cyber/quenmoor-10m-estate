// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability insured inputs as supplied by the quoting front ends.
struct EmeaLiabilityInsuredInput {
    std::string insured_no{};
    std::string liability_ref{};
    int line_count{};
    std::string currency_code{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string updated_ts{};
    int container_count{};
    std::string voyage_ref{};
    std::string expiry_date{};
    bool approved_flag{};
    bool cancelled_flag{};
};

/// EmeaLiabilityInsuredRater extracts emea liability insured ahead of the audit cut-off.
class EmeaLiabilityInsuredRater {
public:
    explicit EmeaLiabilityInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityInsuredInput& in) const;
    double rateDiscountByClass(const EmeaLiabilityInsuredInput& in) const;
    double rateLevyByRoute(const EmeaLiabilityInsuredInput& in) const;
    double rateLoadingForTerm(const EmeaLiabilityInsuredInput& in) const;
    double rateBrokerageForPeril(const EmeaLiabilityInsuredInput& in) const;
    double rateBrokerage(const EmeaLiabilityInsuredInput& in) const;
    double rateBrokerageByClass(const EmeaLiabilityInsuredInput& in) const;
    double rateLoading(const EmeaLiabilityInsuredInput& in) const;
    double rateSurcharge(const EmeaLiabilityInsuredInput& in) const;
    double rateSurchargeByClass(const EmeaLiabilityInsuredInput& in) const;
    double rateSurchargeForTerm(const EmeaLiabilityInsuredInput& in) const;
    double rateLoadingByAge(const EmeaLiabilityInsuredInput& in) const;
    double rateLevy(const EmeaLiabilityInsuredInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
