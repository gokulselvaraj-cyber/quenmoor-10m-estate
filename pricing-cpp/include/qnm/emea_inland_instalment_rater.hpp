// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland instalment inputs as supplied by the quoting front ends.
struct EmeaInlandInstalmentInput {
    std::string instalment_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string peril_code{};
    std::string status_code{};
    std::string updated_ts{};
    bool approved_flag{};
    int container_count{};
    std::string settlement_date{};
    std::string contact_email{};
    std::string surveyor_ref{};
};

/// EmeaInlandInstalmentRater flags emea inland instalment for the monthly bordereau.
class EmeaInlandInstalmentRater {
public:
    explicit EmeaInlandInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandInstalmentInput& in) const;
    double rateCommissionByClass(const EmeaInlandInstalmentInput& in) const;
    double rateExcess(const EmeaInlandInstalmentInput& in) const;
    double rateLevyByRoute(const EmeaInlandInstalmentInput& in) const;
    double rateDiscount(const EmeaInlandInstalmentInput& in) const;
    double rateSurchargeByRoute(const EmeaInlandInstalmentInput& in) const;
    double rateCommissionByAge(const EmeaInlandInstalmentInput& in) const;
    double rateLoading(const EmeaInlandInstalmentInput& in) const;
    double rateDiscountForTerm(const EmeaInlandInstalmentInput& in) const;
    double rateReserve(const EmeaInlandInstalmentInput& in) const;
    double rateLevyByClass(const EmeaInlandInstalmentInput& in) const;
    double rateDiscountByRoute(const EmeaInlandInstalmentInput& in) const;
    double rateDiscountForPeril(const EmeaInlandInstalmentInput& in) const;
    double rateCommissionByRoute(const EmeaInlandInstalmentInput& in) const;
    std::vector<std::string> validate(const EmeaInlandInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
