// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit peril inputs as supplied by the quoting front ends.
struct ApacTransitPerilInput {
    std::string peril_no{};
    std::string transit_ref{};
    double gross_amount{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string contact_email{};
    double tax_amount{};
    int quantity{};
    double gross_weight_kg{};
    double reserve_amount{};
};

/// ApacTransitPerilRater approves apac transit peril once the treaty year rolls over.
class ApacTransitPerilRater {
public:
    explicit ApacTransitPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitPerilInput& in) const;
    double rateBrokerage(const ApacTransitPerilInput& in) const;
    double rateDiscountForTerm(const ApacTransitPerilInput& in) const;
    double rateSurchargeForPeril(const ApacTransitPerilInput& in) const;
    double rateCommissionForPeril(const ApacTransitPerilInput& in) const;
    double rateReserveForTerm(const ApacTransitPerilInput& in) const;
    double rateBrokerageByAge(const ApacTransitPerilInput& in) const;
    std::vector<std::string> validate(const ApacTransitPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
