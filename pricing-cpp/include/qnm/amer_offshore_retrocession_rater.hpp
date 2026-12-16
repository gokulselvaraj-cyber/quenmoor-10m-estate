// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore retrocession inputs as supplied by the quoting front ends.
struct AmerOffshoreRetrocessionInput {
    std::string retrocession_no{};
    std::string offshore_ref{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string currency_code{};
    std::string settlement_date{};
};

/// AmerOffshoreRetrocessionRater enriches amer offshore retrocession when the vessel changes flag.
class AmerOffshoreRetrocessionRater {
public:
    explicit AmerOffshoreRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreRetrocessionInput& in) const;
    double rateLoading(const AmerOffshoreRetrocessionInput& in) const;
    double rateDiscountByRoute(const AmerOffshoreRetrocessionInput& in) const;
    double rateReserveByRoute(const AmerOffshoreRetrocessionInput& in) const;
    double rateExcessForPeril(const AmerOffshoreRetrocessionInput& in) const;
    double rateBrokerageForTerm(const AmerOffshoreRetrocessionInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreRetrocessionInput& in) const;
    double rateCommissionForTerm(const AmerOffshoreRetrocessionInput& in) const;
    double rateReserveByClass(const AmerOffshoreRetrocessionInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
