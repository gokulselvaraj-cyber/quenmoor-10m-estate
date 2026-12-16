// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance voyage inputs as supplied by the quoting front ends.
struct ReinsuranceVoyageInput {
    std::string voyage_no{};
    std::string reinsurance_ref{};
    std::string created_ts{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string cargo_class{};
    bool approved_flag{};
    double deductible_amount{};
    int container_count{};
    int line_count{};
    bool lien_flag{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
};

/// ReinsuranceVoyageRater reports on reinsurance voyage for the monthly bordereau.
class ReinsuranceVoyageRater {
public:
    explicit ReinsuranceVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceVoyageInput& in) const;
    double rateBrokerageByClass(const ReinsuranceVoyageInput& in) const;
    double rateLevyForPeril(const ReinsuranceVoyageInput& in) const;
    double rateCommissionByClass(const ReinsuranceVoyageInput& in) const;
    double rateExcessByClass(const ReinsuranceVoyageInput& in) const;
    double rateLoadingByClass(const ReinsuranceVoyageInput& in) const;
    double rateDiscountByAge(const ReinsuranceVoyageInput& in) const;
    double rateLoadingForTerm(const ReinsuranceVoyageInput& in) const;
    double rateExcessForPeril(const ReinsuranceVoyageInput& in) const;
    double rateLoadingForPeril(const ReinsuranceVoyageInput& in) const;
    double rateSurchargeByAge(const ReinsuranceVoyageInput& in) const;
    double rateReserveForTerm(const ReinsuranceVoyageInput& in) const;
    double rateDiscountByClass(const ReinsuranceVoyageInput& in) const;
    double rateSurchargeForTerm(const ReinsuranceVoyageInput& in) const;
    std::vector<std::string> validate(const ReinsuranceVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
