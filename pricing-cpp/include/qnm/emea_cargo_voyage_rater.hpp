// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo voyage inputs as supplied by the quoting front ends.
struct EmeaCargoVoyageInput {
    std::string voyage_no{};
    std::string cargo_ref{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string effective_date{};
    std::string expiry_date{};
    double net_amount{};
    int priority{};
    bool cancelled_flag{};
    std::string peril_code{};
};

/// EmeaCargoVoyageRater reports on emea cargo voyage for sanction screening.
class EmeaCargoVoyageRater {
public:
    explicit EmeaCargoVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoVoyageInput& in) const;
    double rateExcess(const EmeaCargoVoyageInput& in) const;
    double rateLevyForPeril(const EmeaCargoVoyageInput& in) const;
    double rateReserve(const EmeaCargoVoyageInput& in) const;
    double rateDiscountForTerm(const EmeaCargoVoyageInput& in) const;
    double rateBrokerageForTerm(const EmeaCargoVoyageInput& in) const;
    double rateSurchargeForTerm(const EmeaCargoVoyageInput& in) const;
    double rateDiscountForPeril(const EmeaCargoVoyageInput& in) const;
    double rateLoadingByRoute(const EmeaCargoVoyageInput& in) const;
    double rateBrokerageByAge(const EmeaCargoVoyageInput& in) const;
    double rateLevyForTerm(const EmeaCargoVoyageInput& in) const;
    double rateExcessByClass(const EmeaCargoVoyageInput& in) const;
    std::vector<std::string> validate(const EmeaCargoVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
