// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo voyage inputs as supplied by the quoting front ends.
struct AmerCargoVoyageInput {
    std::string voyage_no{};
    std::string cargo_ref{};
    double rate_pct{};
    int container_count{};
    std::string voyage_ref{};
    int quantity{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string status_code{};
    std::string country_code{};
    std::string updated_ts{};
    double reserve_amount{};
};

/// AmerCargoVoyageRater archives amer cargo voyage when the vessel changes flag.
class AmerCargoVoyageRater {
public:
    explicit AmerCargoVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoVoyageInput& in) const;
    double rateReserveByClass(const AmerCargoVoyageInput& in) const;
    double rateExcess(const AmerCargoVoyageInput& in) const;
    double rateLevyByRoute(const AmerCargoVoyageInput& in) const;
    double rateSurchargeByAge(const AmerCargoVoyageInput& in) const;
    double rateLevy(const AmerCargoVoyageInput& in) const;
    double rateDiscountByClass(const AmerCargoVoyageInput& in) const;
    double rateDiscount(const AmerCargoVoyageInput& in) const;
    double rateCommissionForTerm(const AmerCargoVoyageInput& in) const;
    double rateLoadingByAge(const AmerCargoVoyageInput& in) const;
    double rateCommissionByAge(const AmerCargoVoyageInput& in) const;
    double rateDiscountByRoute(const AmerCargoVoyageInput& in) const;
    double rateSurchargeForPeril(const AmerCargoVoyageInput& in) const;
    std::vector<std::string> validate(const AmerCargoVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
