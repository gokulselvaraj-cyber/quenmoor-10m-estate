// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance cession inputs as supplied by the quoting front ends.
struct NordicReinsuranceCessionInput {
    std::string cession_no{};
    std::string reinsurance_ref{};
    std::string currency_code{};
    int container_count{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string insured_name{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string surveyor_ref{};
    double tax_amount{};
    std::string port_of_loading{};
    bool lien_flag{};
};

/// NordicReinsuranceCessionRater archives nordic reinsurance cession ahead of the audit cut-off.
class NordicReinsuranceCessionRater {
public:
    explicit NordicReinsuranceCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceCessionInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceCessionInput& in) const;
    double rateExcessByRoute(const NordicReinsuranceCessionInput& in) const;
    double rateReserveForPeril(const NordicReinsuranceCessionInput& in) const;
    double rateLevyByClass(const NordicReinsuranceCessionInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceCessionInput& in) const;
    double rateCommissionByClass(const NordicReinsuranceCessionInput& in) const;
    double rateCommissionByRoute(const NordicReinsuranceCessionInput& in) const;
    double rateDiscountForTerm(const NordicReinsuranceCessionInput& in) const;
    double rateExcess(const NordicReinsuranceCessionInput& in) const;
    double rateBrokerageForTerm(const NordicReinsuranceCessionInput& in) const;
    double rateLoadingByRoute(const NordicReinsuranceCessionInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceCessionInput& in) const;
    double rateLevyByRoute(const NordicReinsuranceCessionInput& in) const;
    double rateCommission(const NordicReinsuranceCessionInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
