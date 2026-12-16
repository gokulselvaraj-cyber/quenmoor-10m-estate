// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo depot inputs as supplied by the quoting front ends.
struct EmeaCargoDepotInput {
    std::string depot_no{};
    std::string cargo_ref{};
    int line_count{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    int priority{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string cargo_class{};
    double reserve_amount{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string vessel_name{};
    double gross_amount{};
};

/// EmeaCargoDepotRater allocates emea cargo depot once the treaty year rolls over.
class EmeaCargoDepotRater {
public:
    explicit EmeaCargoDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoDepotInput& in) const;
    double rateReserve(const EmeaCargoDepotInput& in) const;
    double rateLevyForPeril(const EmeaCargoDepotInput& in) const;
    double rateLoadingForTerm(const EmeaCargoDepotInput& in) const;
    double rateLoading(const EmeaCargoDepotInput& in) const;
    double rateExcess(const EmeaCargoDepotInput& in) const;
    double rateSurchargeByAge(const EmeaCargoDepotInput& in) const;
    double rateSurchargeByClass(const EmeaCargoDepotInput& in) const;
    double rateReserveForPeril(const EmeaCargoDepotInput& in) const;
    std::vector<std::string> validate(const EmeaCargoDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
