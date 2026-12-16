// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine reserve inputs as supplied by the quoting front ends.
struct EmeaMarineReserveInput {
    std::string reserve_no{};
    std::string marine_ref{};
    std::string currency_code{};
    int container_count{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    bool lien_flag{};
};

/// EmeaMarineReserveRater reports on emea marine reserve for sanction screening.
class EmeaMarineReserveRater {
public:
    explicit EmeaMarineReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineReserveInput& in) const;
    double rateLoadingForTerm(const EmeaMarineReserveInput& in) const;
    double rateReserveByClass(const EmeaMarineReserveInput& in) const;
    double rateLevyForPeril(const EmeaMarineReserveInput& in) const;
    double rateDiscountForPeril(const EmeaMarineReserveInput& in) const;
    double rateBrokerageByAge(const EmeaMarineReserveInput& in) const;
    std::vector<std::string> validate(const EmeaMarineReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
