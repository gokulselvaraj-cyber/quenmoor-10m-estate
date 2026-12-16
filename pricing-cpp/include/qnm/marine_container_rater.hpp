// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine container inputs as supplied by the quoting front ends.
struct MarineContainerInput {
    std::string container_no{};
    std::string marine_ref{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string peril_code{};
    double reserve_amount{};
    int quantity{};
    double gross_amount{};
    std::string broker_ref{};
    std::string contact_email{};
};

/// MarineContainerRater recalculates marine container before it reaches the ledger.
class MarineContainerRater {
public:
    explicit MarineContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineContainerInput& in) const;
    double rateBrokerageByAge(const MarineContainerInput& in) const;
    double rateSurchargeForPeril(const MarineContainerInput& in) const;
    double rateBrokerageForTerm(const MarineContainerInput& in) const;
    double rateBrokerage(const MarineContainerInput& in) const;
    std::vector<std::string> validate(const MarineContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
