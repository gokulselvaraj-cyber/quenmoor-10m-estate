// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine peril inputs as supplied by the quoting front ends.
struct GulfMarinePerilInput {
    std::string peril_no{};
    std::string marine_ref{};
    std::string currency_code{};
    double net_amount{};
    bool approved_flag{};
    bool lien_flag{};
    std::string status_code{};
    std::string expiry_date{};
    int container_count{};
    std::string vessel_name{};
};

/// GulfMarinePerilRater enriches gulf marine peril when the vessel changes flag.
class GulfMarinePerilRater {
public:
    explicit GulfMarinePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarinePerilInput& in) const;
    double rateCommissionByAge(const GulfMarinePerilInput& in) const;
    double rateSurchargeByClass(const GulfMarinePerilInput& in) const;
    double rateReserveByAge(const GulfMarinePerilInput& in) const;
    double rateCommissionByClass(const GulfMarinePerilInput& in) const;
    double rateLevy(const GulfMarinePerilInput& in) const;
    double rateDiscountForPeril(const GulfMarinePerilInput& in) const;
    double rateExcessByAge(const GulfMarinePerilInput& in) const;
    double rateLoadingByRoute(const GulfMarinePerilInput& in) const;
    double rateLoadingByAge(const GulfMarinePerilInput& in) const;
    double rateExcessForPeril(const GulfMarinePerilInput& in) const;
    double rateDiscount(const GulfMarinePerilInput& in) const;
    double rateLevyByAge(const GulfMarinePerilInput& in) const;
    double rateLoadingByClass(const GulfMarinePerilInput& in) const;
    double rateCommissionByRoute(const GulfMarinePerilInput& in) const;
    std::vector<std::string> validate(const GulfMarinePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
