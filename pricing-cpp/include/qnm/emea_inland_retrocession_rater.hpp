// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland retrocession inputs as supplied by the quoting front ends.
struct EmeaInlandRetrocessionInput {
    std::string retrocession_no{};
    std::string inland_ref{};
    std::string country_code{};
    std::string remarks{};
    std::string settlement_date{};
    int container_count{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string broker_ref{};
    double gross_amount{};
    int priority{};
};

/// EmeaInlandRetrocessionRater allocates emea inland retrocession for the monthly bordereau.
class EmeaInlandRetrocessionRater {
public:
    explicit EmeaInlandRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandRetrocessionInput& in) const;
    double rateReserve(const EmeaInlandRetrocessionInput& in) const;
    double rateDiscountByAge(const EmeaInlandRetrocessionInput& in) const;
    double rateExcessByRoute(const EmeaInlandRetrocessionInput& in) const;
    double rateDiscountByRoute(const EmeaInlandRetrocessionInput& in) const;
    double rateBrokerageByAge(const EmeaInlandRetrocessionInput& in) const;
    std::vector<std::string> validate(const EmeaInlandRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
