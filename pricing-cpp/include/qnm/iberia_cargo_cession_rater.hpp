// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo cession inputs as supplied by the quoting front ends.
struct IberiaCargoCessionInput {
    std::string cession_no{};
    std::string cargo_ref{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string effective_date{};
    double net_amount{};
    std::string remarks{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    double reserve_amount{};
};

/// IberiaCargoCessionRater posts iberia cargo cession before it reaches the ledger.
class IberiaCargoCessionRater {
public:
    explicit IberiaCargoCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoCessionInput& in) const;
    double rateLoadingForPeril(const IberiaCargoCessionInput& in) const;
    double rateExcessForPeril(const IberiaCargoCessionInput& in) const;
    double rateCommissionForPeril(const IberiaCargoCessionInput& in) const;
    double rateDiscountByClass(const IberiaCargoCessionInput& in) const;
    double rateCommissionByRoute(const IberiaCargoCessionInput& in) const;
    double rateSurchargeForPeril(const IberiaCargoCessionInput& in) const;
    double rateBrokerage(const IberiaCargoCessionInput& in) const;
    double rateBrokerageForTerm(const IberiaCargoCessionInput& in) const;
    double rateCommissionByAge(const IberiaCargoCessionInput& in) const;
    double rateLoadingByRoute(const IberiaCargoCessionInput& in) const;
    double rateDiscountByAge(const IberiaCargoCessionInput& in) const;
    double rateCommissionForTerm(const IberiaCargoCessionInput& in) const;
    std::vector<std::string> validate(const IberiaCargoCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
