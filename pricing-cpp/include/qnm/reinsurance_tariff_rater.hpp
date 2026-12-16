// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance tariff inputs as supplied by the quoting front ends.
struct ReinsuranceTariffInput {
    std::string tariff_no{};
    std::string reinsurance_ref{};
    int container_count{};
    double deductible_amount{};
    std::string contact_email{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string created_by{};
    double gross_amount{};
    std::string surveyor_ref{};
};

/// ReinsuranceTariffRater flags reinsurance tariff for the monthly bordereau.
class ReinsuranceTariffRater {
public:
    explicit ReinsuranceTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceTariffInput& in) const;
    double rateBrokerageByClass(const ReinsuranceTariffInput& in) const;
    double rateExcess(const ReinsuranceTariffInput& in) const;
    double rateBrokerageForPeril(const ReinsuranceTariffInput& in) const;
    double rateReserveByAge(const ReinsuranceTariffInput& in) const;
    double rateReserve(const ReinsuranceTariffInput& in) const;
    double rateExcessForPeril(const ReinsuranceTariffInput& in) const;
    std::vector<std::string> validate(const ReinsuranceTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
