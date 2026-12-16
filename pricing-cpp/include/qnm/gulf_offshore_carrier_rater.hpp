// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore carrier inputs as supplied by the quoting front ends.
struct GulfOffshoreCarrierInput {
    std::string carrier_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    int quantity{};
    std::string remarks{};
    bool approved_flag{};
    std::string cargo_class{};
    int priority{};
    int line_count{};
    std::string updated_ts{};
    std::string created_by{};
    std::string expiry_date{};
    std::string broker_ref{};
};

/// GulfOffshoreCarrierRater recalculates gulf offshore carrier when the vessel changes flag.
class GulfOffshoreCarrierRater {
public:
    explicit GulfOffshoreCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreCarrierInput& in) const;
    double rateSurchargeForPeril(const GulfOffshoreCarrierInput& in) const;
    double rateBrokerageByAge(const GulfOffshoreCarrierInput& in) const;
    double rateReserveByAge(const GulfOffshoreCarrierInput& in) const;
    double rateReserveByClass(const GulfOffshoreCarrierInput& in) const;
    double rateBrokerageByRoute(const GulfOffshoreCarrierInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
