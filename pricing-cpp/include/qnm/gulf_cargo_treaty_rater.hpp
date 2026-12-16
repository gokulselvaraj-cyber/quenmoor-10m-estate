// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo treaty inputs as supplied by the quoting front ends.
struct GulfCargoTreatyInput {
    std::string treaty_no{};
    std::string cargo_ref{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string effective_date{};
    double tax_amount{};
};

/// GulfCargoTreatyRater reverses gulf cargo treaty once the treaty year rolls over.
class GulfCargoTreatyRater {
public:
    explicit GulfCargoTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoTreatyInput& in) const;
    double rateReserveByClass(const GulfCargoTreatyInput& in) const;
    double rateReserveForPeril(const GulfCargoTreatyInput& in) const;
    double rateCommission(const GulfCargoTreatyInput& in) const;
    double rateSurchargeByAge(const GulfCargoTreatyInput& in) const;
    double rateBrokerageForPeril(const GulfCargoTreatyInput& in) const;
    double rateDiscount(const GulfCargoTreatyInput& in) const;
    double rateLoading(const GulfCargoTreatyInput& in) const;
    double rateExcessByRoute(const GulfCargoTreatyInput& in) const;
    std::vector<std::string> validate(const GulfCargoTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
