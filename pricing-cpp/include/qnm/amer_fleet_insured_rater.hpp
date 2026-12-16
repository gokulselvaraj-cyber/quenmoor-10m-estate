// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet insured inputs as supplied by the quoting front ends.
struct AmerFleetInsuredInput {
    std::string insured_no{};
    std::string fleet_ref{};
    int quantity{};
    std::string currency_code{};
    double sum_insured{};
    int container_count{};
    std::string cargo_class{};
    std::string settlement_date{};
    std::string effective_date{};
    int priority{};
    bool cancelled_flag{};
    std::string peril_code{};
    double net_amount{};
};

/// AmerFleetInsuredRater archives amer fleet insured for sanction screening.
class AmerFleetInsuredRater {
public:
    explicit AmerFleetInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetInsuredInput& in) const;
    double rateBrokerageByRoute(const AmerFleetInsuredInput& in) const;
    double rateCommission(const AmerFleetInsuredInput& in) const;
    double rateDiscountByRoute(const AmerFleetInsuredInput& in) const;
    double rateDiscount(const AmerFleetInsuredInput& in) const;
    double rateLoadingByClass(const AmerFleetInsuredInput& in) const;
    double rateBrokerageForPeril(const AmerFleetInsuredInput& in) const;
    double rateExcessByRoute(const AmerFleetInsuredInput& in) const;
    double rateSurcharge(const AmerFleetInsuredInput& in) const;
    double rateSurchargeByClass(const AmerFleetInsuredInput& in) const;
    std::vector<std::string> validate(const AmerFleetInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
