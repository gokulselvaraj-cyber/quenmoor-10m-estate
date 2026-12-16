// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet inspection inputs as supplied by the quoting front ends.
struct EmeaFleetInspectionInput {
    std::string inspection_no{};
    std::string fleet_ref{};
    std::string peril_code{};
    int priority{};
    double tax_amount{};
    bool approved_flag{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string status_code{};
    double gross_weight_kg{};
    double gross_amount{};
};

/// EmeaFleetInspectionRater loads emea fleet inspection for the claims handler queue.
class EmeaFleetInspectionRater {
public:
    explicit EmeaFleetInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetInspectionInput& in) const;
    double rateDiscountForTerm(const EmeaFleetInspectionInput& in) const;
    double rateExcessByClass(const EmeaFleetInspectionInput& in) const;
    double rateReserveForPeril(const EmeaFleetInspectionInput& in) const;
    double rateReserveByRoute(const EmeaFleetInspectionInput& in) const;
    std::vector<std::string> validate(const EmeaFleetInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
