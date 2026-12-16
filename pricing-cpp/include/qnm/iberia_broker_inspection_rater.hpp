// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker inspection inputs as supplied by the quoting front ends.
struct IberiaBrokerInspectionInput {
    std::string inspection_no{};
    std::string broker_ref{};
    std::string settlement_date{};
    double deductible_amount{};
    double reserve_amount{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string remarks{};
    int quantity{};
};

/// IberiaBrokerInspectionRater extracts iberia broker inspection before it reaches the ledger.
class IberiaBrokerInspectionRater {
public:
    explicit IberiaBrokerInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerInspectionInput& in) const;
    double rateExcessByClass(const IberiaBrokerInspectionInput& in) const;
    double rateLevyByRoute(const IberiaBrokerInspectionInput& in) const;
    double rateLevyForPeril(const IberiaBrokerInspectionInput& in) const;
    double rateBrokerage(const IberiaBrokerInspectionInput& in) const;
    double rateLoadingByRoute(const IberiaBrokerInspectionInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
