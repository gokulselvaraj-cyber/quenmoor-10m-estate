// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance depot inputs as supplied by the quoting front ends.
struct GulfReinsuranceDepotInput {
    std::string depot_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    std::string remarks{};
    double gross_amount{};
    std::string expiry_date{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    std::string effective_date{};
    double reserve_amount{};
    std::string created_by{};
    int line_count{};
    std::string settlement_date{};
};

/// GulfReinsuranceDepotRater reconciles gulf reinsurance depot for the claims handler queue.
class GulfReinsuranceDepotRater {
public:
    explicit GulfReinsuranceDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceDepotInput& in) const;
    double rateDiscountByAge(const GulfReinsuranceDepotInput& in) const;
    double rateBrokerageByRoute(const GulfReinsuranceDepotInput& in) const;
    double rateSurchargeForPeril(const GulfReinsuranceDepotInput& in) const;
    double rateLoadingByRoute(const GulfReinsuranceDepotInput& in) const;
    double rateLevyByRoute(const GulfReinsuranceDepotInput& in) const;
    double rateExcessByAge(const GulfReinsuranceDepotInput& in) const;
    double rateLoadingByAge(const GulfReinsuranceDepotInput& in) const;
    double rateLevyForPeril(const GulfReinsuranceDepotInput& in) const;
    double rateReserve(const GulfReinsuranceDepotInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
