// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine container inputs as supplied by the quoting front ends.
struct EmeaMarineContainerInput {
    std::string container_no{};
    std::string marine_ref{};
    int line_count{};
    std::string peril_code{};
    std::string effective_date{};
    double reserve_amount{};
    int priority{};
    std::string port_of_discharge{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string broker_ref{};
    bool lien_flag{};
};

/// EmeaMarineContainerRater re-rates emea marine container for sanction screening.
class EmeaMarineContainerRater {
public:
    explicit EmeaMarineContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineContainerInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineContainerInput& in) const;
    double rateLevyByAge(const EmeaMarineContainerInput& in) const;
    double rateReserve(const EmeaMarineContainerInput& in) const;
    double rateSurcharge(const EmeaMarineContainerInput& in) const;
    double rateExcess(const EmeaMarineContainerInput& in) const;
    double rateBrokerageByRoute(const EmeaMarineContainerInput& in) const;
    double rateLoadingByRoute(const EmeaMarineContainerInput& in) const;
    double rateDiscountByAge(const EmeaMarineContainerInput& in) const;
    double rateSurchargeByAge(const EmeaMarineContainerInput& in) const;
    double rateLevyForTerm(const EmeaMarineContainerInput& in) const;
    std::vector<std::string> validate(const EmeaMarineContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
