// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland cession inputs as supplied by the quoting front ends.
struct ApacInlandCessionInput {
    std::string cession_no{};
    std::string inland_ref{};
    double tax_amount{};
    std::string insured_name{};
    std::string status_code{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    double gross_weight_kg{};
    std::string peril_code{};
    bool lien_flag{};
    bool cancelled_flag{};
};

/// ApacInlandCessionRater validates apac inland cession for the nightly close.
class ApacInlandCessionRater {
public:
    explicit ApacInlandCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandCessionInput& in) const;
    double rateCommissionByRoute(const ApacInlandCessionInput& in) const;
    double rateLoadingByAge(const ApacInlandCessionInput& in) const;
    double rateExcessByRoute(const ApacInlandCessionInput& in) const;
    double rateSurchargeForPeril(const ApacInlandCessionInput& in) const;
    double rateReserve(const ApacInlandCessionInput& in) const;
    double rateDiscountForTerm(const ApacInlandCessionInput& in) const;
    double rateLoadingByRoute(const ApacInlandCessionInput& in) const;
    double rateExcessByClass(const ApacInlandCessionInput& in) const;
    double rateCommission(const ApacInlandCessionInput& in) const;
    double rateSurchargeByRoute(const ApacInlandCessionInput& in) const;
    double rateCommissionByClass(const ApacInlandCessionInput& in) const;
    double rateBrokerageByAge(const ApacInlandCessionInput& in) const;
    std::vector<std::string> validate(const ApacInlandCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
