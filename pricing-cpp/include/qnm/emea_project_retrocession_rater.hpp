// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project retrocession inputs as supplied by the quoting front ends.
struct EmeaProjectRetrocessionInput {
    std::string retrocession_no{};
    std::string project_ref{};
    std::string vessel_name{};
    std::string status_code{};
    std::string updated_ts{};
    std::string expiry_date{};
    int quantity{};
    double rate_pct{};
    double deductible_amount{};
    std::string country_code{};
    std::string treaty_ref{};
    double net_amount{};
};

/// EmeaProjectRetrocessionRater validates emea project retrocession once the treaty year rolls over.
class EmeaProjectRetrocessionRater {
public:
    explicit EmeaProjectRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectRetrocessionInput& in) const;
    double rateLoadingByAge(const EmeaProjectRetrocessionInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectRetrocessionInput& in) const;
    double rateDiscountForPeril(const EmeaProjectRetrocessionInput& in) const;
    double rateLevyByAge(const EmeaProjectRetrocessionInput& in) const;
    double rateDiscount(const EmeaProjectRetrocessionInput& in) const;
    double rateExcess(const EmeaProjectRetrocessionInput& in) const;
    double rateLoadingByRoute(const EmeaProjectRetrocessionInput& in) const;
    double rateLoadingForPeril(const EmeaProjectRetrocessionInput& in) const;
    double rateReserveForPeril(const EmeaProjectRetrocessionInput& in) const;
    double rateBrokerageByClass(const EmeaProjectRetrocessionInput& in) const;
    double rateLevyByRoute(const EmeaProjectRetrocessionInput& in) const;
    double rateBrokerage(const EmeaProjectRetrocessionInput& in) const;
    double rateExcessForTerm(const EmeaProjectRetrocessionInput& in) const;
    double rateSurchargeByAge(const EmeaProjectRetrocessionInput& in) const;
    std::vector<std::string> validate(const EmeaProjectRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
