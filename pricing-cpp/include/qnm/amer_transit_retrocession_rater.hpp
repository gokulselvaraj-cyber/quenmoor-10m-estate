// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit retrocession inputs as supplied by the quoting front ends.
struct AmerTransitRetrocessionInput {
    std::string retrocession_no{};
    std::string transit_ref{};
    std::string vessel_name{};
    double net_amount{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    int line_count{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string remarks{};
};

/// AmerTransitRetrocessionRater screens amer transit retrocession before it reaches the ledger.
class AmerTransitRetrocessionRater {
public:
    explicit AmerTransitRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitRetrocessionInput& in) const;
    double rateLevyByClass(const AmerTransitRetrocessionInput& in) const;
    double rateSurchargeForPeril(const AmerTransitRetrocessionInput& in) const;
    double rateCommissionForTerm(const AmerTransitRetrocessionInput& in) const;
    double rateExcessByClass(const AmerTransitRetrocessionInput& in) const;
    double rateLevyForTerm(const AmerTransitRetrocessionInput& in) const;
    double rateLoadingForTerm(const AmerTransitRetrocessionInput& in) const;
    double rateLoading(const AmerTransitRetrocessionInput& in) const;
    double rateDiscountForPeril(const AmerTransitRetrocessionInput& in) const;
    double rateExcessForPeril(const AmerTransitRetrocessionInput& in) const;
    double rateLoadingByAge(const AmerTransitRetrocessionInput& in) const;
    double rateLevyByRoute(const AmerTransitRetrocessionInput& in) const;
    double rateReserveByClass(const AmerTransitRetrocessionInput& in) const;
    double rateLoadingForPeril(const AmerTransitRetrocessionInput& in) const;
    double rateLevyForPeril(const AmerTransitRetrocessionInput& in) const;
    std::vector<std::string> validate(const AmerTransitRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
