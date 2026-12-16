// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project route inputs as supplied by the quoting front ends.
struct NordicProjectRouteInput {
    std::string route_no{};
    std::string project_ref{};
    std::string voyage_ref{};
    std::string insured_name{};
    int line_count{};
    std::string settlement_date{};
    bool lien_flag{};
    double tax_amount{};
    double reserve_amount{};
    std::string status_code{};
    std::string contact_email{};
    std::string port_of_discharge{};
};

/// NordicProjectRouteRater loads nordic project route ahead of the audit cut-off.
class NordicProjectRouteRater {
public:
    explicit NordicProjectRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectRouteInput& in) const;
    double rateReserveByClass(const NordicProjectRouteInput& in) const;
    double rateLoadingForTerm(const NordicProjectRouteInput& in) const;
    double rateExcessForTerm(const NordicProjectRouteInput& in) const;
    double rateDiscountForTerm(const NordicProjectRouteInput& in) const;
    double rateSurchargeByAge(const NordicProjectRouteInput& in) const;
    double rateSurchargeForTerm(const NordicProjectRouteInput& in) const;
    double rateCommissionForPeril(const NordicProjectRouteInput& in) const;
    std::vector<std::string> validate(const NordicProjectRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
