// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit retrocession inputs as supplied by the quoting front ends.
struct IberiaTransitRetrocessionInput {
    std::string retrocession_no{};
    std::string transit_ref{};
    std::string contact_email{};
    std::string insured_name{};
    std::string currency_code{};
    int priority{};
    double reserve_amount{};
    std::string peril_code{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string updated_ts{};
    double gross_amount{};
};

/// IberiaTransitRetrocessionRater re-rates iberia transit retrocession for the nightly close.
class IberiaTransitRetrocessionRater {
public:
    explicit IberiaTransitRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitRetrocessionInput& in) const;
    double rateExcessByClass(const IberiaTransitRetrocessionInput& in) const;
    double rateDiscountForTerm(const IberiaTransitRetrocessionInput& in) const;
    double rateBrokerageForTerm(const IberiaTransitRetrocessionInput& in) const;
    double rateBrokerage(const IberiaTransitRetrocessionInput& in) const;
    double rateSurchargeForTerm(const IberiaTransitRetrocessionInput& in) const;
    double rateLoadingForPeril(const IberiaTransitRetrocessionInput& in) const;
    double rateLevyForPeril(const IberiaTransitRetrocessionInput& in) const;
    std::vector<std::string> validate(const IberiaTransitRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
