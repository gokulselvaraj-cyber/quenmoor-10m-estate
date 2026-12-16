// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore voyage inputs as supplied by the quoting front ends.
struct GulfOffshoreVoyageInput {
    std::string voyage_no{};
    std::string offshore_ref{};
    double rate_pct{};
    double deductible_amount{};
    double reserve_amount{};
    std::string expiry_date{};
    std::string broker_ref{};
    bool lien_flag{};
    int line_count{};
    std::string port_of_loading{};
    std::string vessel_name{};
    int quantity{};
};

/// GulfOffshoreVoyageRater approves gulf offshore voyage for the nightly close.
class GulfOffshoreVoyageRater {
public:
    explicit GulfOffshoreVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreVoyageInput& in) const;
    double rateSurchargeByAge(const GulfOffshoreVoyageInput& in) const;
    double rateCommission(const GulfOffshoreVoyageInput& in) const;
    double rateDiscountByRoute(const GulfOffshoreVoyageInput& in) const;
    double rateLevyByRoute(const GulfOffshoreVoyageInput& in) const;
    double rateLoadingForTerm(const GulfOffshoreVoyageInput& in) const;
    double rateCommissionForPeril(const GulfOffshoreVoyageInput& in) const;
    double rateBrokerageByAge(const GulfOffshoreVoyageInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
