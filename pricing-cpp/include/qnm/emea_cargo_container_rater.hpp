// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo container inputs as supplied by the quoting front ends.
struct EmeaCargoContainerInput {
    std::string container_no{};
    std::string cargo_ref{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string broker_ref{};
    std::string expiry_date{};
    int line_count{};
    double deductible_amount{};
    std::string vessel_name{};
    int quantity{};
};

/// EmeaCargoContainerRater screens emea cargo container once the treaty year rolls over.
class EmeaCargoContainerRater {
public:
    explicit EmeaCargoContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoContainerInput& in) const;
    double rateLevyForPeril(const EmeaCargoContainerInput& in) const;
    double rateLevyByClass(const EmeaCargoContainerInput& in) const;
    double rateExcessForPeril(const EmeaCargoContainerInput& in) const;
    double rateDiscount(const EmeaCargoContainerInput& in) const;
    double rateBrokerage(const EmeaCargoContainerInput& in) const;
    double rateLoadingForPeril(const EmeaCargoContainerInput& in) const;
    double rateLevyForTerm(const EmeaCargoContainerInput& in) const;
    double rateDiscountByRoute(const EmeaCargoContainerInput& in) const;
    double rateLevyByRoute(const EmeaCargoContainerInput& in) const;
    double rateExcessForTerm(const EmeaCargoContainerInput& in) const;
    double rateReserveByAge(const EmeaCargoContainerInput& in) const;
    double rateExcessByClass(const EmeaCargoContainerInput& in) const;
    std::vector<std::string> validate(const EmeaCargoContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
