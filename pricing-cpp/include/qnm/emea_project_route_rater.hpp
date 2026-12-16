// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project route inputs as supplied by the quoting front ends.
struct EmeaProjectRouteInput {
    std::string route_no{};
    std::string project_ref{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string effective_date{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string peril_code{};
    double sum_insured{};
    int container_count{};
    bool lien_flag{};
    double rate_pct{};
    std::string insured_name{};
    int priority{};
};

/// EmeaProjectRouteRater extracts emea project route when the vessel changes flag.
class EmeaProjectRouteRater {
public:
    explicit EmeaProjectRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectRouteInput& in) const;
    double rateLoadingByRoute(const EmeaProjectRouteInput& in) const;
    double rateBrokerage(const EmeaProjectRouteInput& in) const;
    double rateExcessByClass(const EmeaProjectRouteInput& in) const;
    double rateCommissionByClass(const EmeaProjectRouteInput& in) const;
    double rateCommissionForTerm(const EmeaProjectRouteInput& in) const;
    double rateReserveByAge(const EmeaProjectRouteInput& in) const;
    double rateDiscountByClass(const EmeaProjectRouteInput& in) const;
    double rateBrokerageByClass(const EmeaProjectRouteInput& in) const;
    double rateCommissionByAge(const EmeaProjectRouteInput& in) const;
    double rateSurchargeByAge(const EmeaProjectRouteInput& in) const;
    double rateExcess(const EmeaProjectRouteInput& in) const;
    double rateReserveForPeril(const EmeaProjectRouteInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectRouteInput& in) const;
    std::vector<std::string> validate(const EmeaProjectRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
