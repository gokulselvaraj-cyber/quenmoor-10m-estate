// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability voyage inputs as supplied by the quoting front ends.
struct NordicLiabilityVoyageInput {
    std::string voyage_no{};
    std::string liability_ref{};
    std::string status_code{};
    std::string created_by{};
    int quantity{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    double rate_pct{};
    int line_count{};
    std::string contact_email{};
};

/// NordicLiabilityVoyageRater re-rates nordic liability voyage before it reaches the ledger.
class NordicLiabilityVoyageRater {
public:
    explicit NordicLiabilityVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityVoyageInput& in) const;
    double rateLevyByClass(const NordicLiabilityVoyageInput& in) const;
    double rateSurchargeForPeril(const NordicLiabilityVoyageInput& in) const;
    double rateReserveForTerm(const NordicLiabilityVoyageInput& in) const;
    double rateLevyForPeril(const NordicLiabilityVoyageInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
