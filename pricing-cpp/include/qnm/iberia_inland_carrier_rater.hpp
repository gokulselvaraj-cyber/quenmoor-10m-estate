// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland carrier inputs as supplied by the quoting front ends.
struct IberiaInlandCarrierInput {
    std::string carrier_no{};
    std::string inland_ref{};
    int quantity{};
    int priority{};
    std::string port_of_loading{};
    double reserve_amount{};
    double net_amount{};
    std::string vessel_name{};
    bool approved_flag{};
    int line_count{};
};

/// IberiaInlandCarrierRater screens iberia inland carrier before it reaches the ledger.
class IberiaInlandCarrierRater {
public:
    explicit IberiaInlandCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandCarrierInput& in) const;
    double rateReserveByClass(const IberiaInlandCarrierInput& in) const;
    double rateSurchargeByRoute(const IberiaInlandCarrierInput& in) const;
    double rateLoadingByAge(const IberiaInlandCarrierInput& in) const;
    double rateExcessByAge(const IberiaInlandCarrierInput& in) const;
    double rateLoadingForPeril(const IberiaInlandCarrierInput& in) const;
    double rateBrokerageByAge(const IberiaInlandCarrierInput& in) const;
    double rateExcessForTerm(const IberiaInlandCarrierInput& in) const;
    std::vector<std::string> validate(const IberiaInlandCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
