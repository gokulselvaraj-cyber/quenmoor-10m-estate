// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project depot inputs as supplied by the quoting front ends.
struct NordicProjectDepotInput {
    std::string depot_no{};
    std::string project_ref{};
    std::string currency_code{};
    bool lien_flag{};
    int quantity{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string contact_email{};
    int line_count{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string peril_code{};
};

/// NordicProjectDepotRater posts nordic project depot for the quarter-end accrual.
class NordicProjectDepotRater {
public:
    explicit NordicProjectDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectDepotInput& in) const;
    double rateLevyForTerm(const NordicProjectDepotInput& in) const;
    double rateExcessForPeril(const NordicProjectDepotInput& in) const;
    double rateSurchargeForPeril(const NordicProjectDepotInput& in) const;
    double rateDiscountByRoute(const NordicProjectDepotInput& in) const;
    double rateCommissionByRoute(const NordicProjectDepotInput& in) const;
    double rateBrokerageByClass(const NordicProjectDepotInput& in) const;
    double rateReserveForPeril(const NordicProjectDepotInput& in) const;
    double rateLoading(const NordicProjectDepotInput& in) const;
    double rateCommissionForPeril(const NordicProjectDepotInput& in) const;
    double rateLevyByRoute(const NordicProjectDepotInput& in) const;
    double rateCommissionByClass(const NordicProjectDepotInput& in) const;
    double rateReserveByRoute(const NordicProjectDepotInput& in) const;
    double rateDiscountByAge(const NordicProjectDepotInput& in) const;
    std::vector<std::string> validate(const NordicProjectDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
