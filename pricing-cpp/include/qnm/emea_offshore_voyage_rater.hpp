// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore voyage inputs as supplied by the quoting front ends.
struct EmeaOffshoreVoyageInput {
    std::string voyage_no{};
    std::string offshore_ref{};
    std::string effective_date{};
    double sum_insured{};
    std::string peril_code{};
    std::string surveyor_ref{};
    int container_count{};
    std::string contact_email{};
    std::string expiry_date{};
    int priority{};
};

/// EmeaOffshoreVoyageRater reverses emea offshore voyage for sanction screening.
class EmeaOffshoreVoyageRater {
public:
    explicit EmeaOffshoreVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreVoyageInput& in) const;
    double rateBrokerageByRoute(const EmeaOffshoreVoyageInput& in) const;
    double rateLevyForPeril(const EmeaOffshoreVoyageInput& in) const;
    double rateCommissionByAge(const EmeaOffshoreVoyageInput& in) const;
    double rateReserveByClass(const EmeaOffshoreVoyageInput& in) const;
    double rateExcessForTerm(const EmeaOffshoreVoyageInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
