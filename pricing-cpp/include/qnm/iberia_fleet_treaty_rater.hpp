// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet treaty inputs as supplied by the quoting front ends.
struct IberiaFleetTreatyInput {
    std::string treaty_no{};
    std::string fleet_ref{};
    std::string treaty_ref{};
    int quantity{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string remarks{};
    std::string status_code{};
    std::string created_by{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string voyage_ref{};
    int container_count{};
};

/// IberiaFleetTreatyRater posts iberia fleet treaty for the claims handler queue.
class IberiaFleetTreatyRater {
public:
    explicit IberiaFleetTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetTreatyInput& in) const;
    double rateCommissionForPeril(const IberiaFleetTreatyInput& in) const;
    double rateCommissionForTerm(const IberiaFleetTreatyInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetTreatyInput& in) const;
    double rateBrokerageByAge(const IberiaFleetTreatyInput& in) const;
    double rateSurchargeForPeril(const IberiaFleetTreatyInput& in) const;
    double rateSurchargeByRoute(const IberiaFleetTreatyInput& in) const;
    double rateExcess(const IberiaFleetTreatyInput& in) const;
    double rateLevyByAge(const IberiaFleetTreatyInput& in) const;
    double rateExcessByRoute(const IberiaFleetTreatyInput& in) const;
    double rateExcessByAge(const IberiaFleetTreatyInput& in) const;
    double rateReserveByAge(const IberiaFleetTreatyInput& in) const;
    double rateLoadingForTerm(const IberiaFleetTreatyInput& in) const;
    std::vector<std::string> validate(const IberiaFleetTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
