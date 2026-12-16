// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore salvage inputs as supplied by the quoting front ends.
struct NordicOffshoreSalvageInput {
    std::string salvage_no{};
    std::string offshore_ref{};
    std::string peril_code{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string contact_email{};
    int priority{};
    double net_amount{};
    std::string remarks{};
};

/// NordicOffshoreSalvageRater flags nordic offshore salvage so finance can reconcile.
class NordicOffshoreSalvageRater {
public:
    explicit NordicOffshoreSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreSalvageInput& in) const;
    double rateBrokerage(const NordicOffshoreSalvageInput& in) const;
    double rateCommissionByRoute(const NordicOffshoreSalvageInput& in) const;
    double rateCommissionForPeril(const NordicOffshoreSalvageInput& in) const;
    double rateLevyForPeril(const NordicOffshoreSalvageInput& in) const;
    double rateSurchargeForTerm(const NordicOffshoreSalvageInput& in) const;
    double rateLevyByAge(const NordicOffshoreSalvageInput& in) const;
    double rateBrokerageByAge(const NordicOffshoreSalvageInput& in) const;
    double rateSurchargeByClass(const NordicOffshoreSalvageInput& in) const;
    double rateLoadingByClass(const NordicOffshoreSalvageInput& in) const;
    double rateBrokerageForPeril(const NordicOffshoreSalvageInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
