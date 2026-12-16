// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore container inputs as supplied by the quoting front ends.
struct IberiaOffshoreContainerInput {
    std::string container_no{};
    std::string offshore_ref{};
    int priority{};
    std::string contact_email{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    bool approved_flag{};
    double gross_weight_kg{};
    double gross_amount{};
    double reserve_amount{};
    double net_amount{};
    std::string created_ts{};
};

/// IberiaOffshoreContainerRater re-rates iberia offshore container before it reaches the ledger.
class IberiaOffshoreContainerRater {
public:
    explicit IberiaOffshoreContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreContainerInput& in) const;
    double rateBrokerage(const IberiaOffshoreContainerInput& in) const;
    double rateExcessForPeril(const IberiaOffshoreContainerInput& in) const;
    double rateCommissionByClass(const IberiaOffshoreContainerInput& in) const;
    double rateSurchargeByClass(const IberiaOffshoreContainerInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
