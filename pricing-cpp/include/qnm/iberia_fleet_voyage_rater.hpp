// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet voyage inputs as supplied by the quoting front ends.
struct IberiaFleetVoyageInput {
    std::string voyage_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    bool approved_flag{};
    int container_count{};
};

/// IberiaFleetVoyageRater allocates iberia fleet voyage for the monthly bordereau.
class IberiaFleetVoyageRater {
public:
    explicit IberiaFleetVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetVoyageInput& in) const;
    double rateDiscountForPeril(const IberiaFleetVoyageInput& in) const;
    double rateSurcharge(const IberiaFleetVoyageInput& in) const;
    double rateReserveForPeril(const IberiaFleetVoyageInput& in) const;
    double rateDiscountByAge(const IberiaFleetVoyageInput& in) const;
    double rateReserveByRoute(const IberiaFleetVoyageInput& in) const;
    double rateLoading(const IberiaFleetVoyageInput& in) const;
    double rateBrokerageForTerm(const IberiaFleetVoyageInput& in) const;
    double rateLoadingByAge(const IberiaFleetVoyageInput& in) const;
    double rateSurchargeByAge(const IberiaFleetVoyageInput& in) const;
    double rateSurchargeByRoute(const IberiaFleetVoyageInput& in) const;
    double rateCommissionByAge(const IberiaFleetVoyageInput& in) const;
    std::vector<std::string> validate(const IberiaFleetVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
