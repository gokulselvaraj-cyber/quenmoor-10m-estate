// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore instalment inputs as supplied by the quoting front ends.
struct EmeaOffshoreInstalmentInput {
    std::string instalment_no{};
    std::string offshore_ref{};
    double tax_amount{};
    int line_count{};
    std::string vessel_name{};
    std::string insured_name{};
    int container_count{};
    std::string remarks{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string expiry_date{};
};

/// EmeaOffshoreInstalmentRater extracts emea offshore instalment when the vessel changes flag.
class EmeaOffshoreInstalmentRater {
public:
    explicit EmeaOffshoreInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreInstalmentInput& in) const;
    double rateCommissionByClass(const EmeaOffshoreInstalmentInput& in) const;
    double rateBrokerageByAge(const EmeaOffshoreInstalmentInput& in) const;
    double rateLoadingByRoute(const EmeaOffshoreInstalmentInput& in) const;
    double rateBrokerageByClass(const EmeaOffshoreInstalmentInput& in) const;
    double rateLoading(const EmeaOffshoreInstalmentInput& in) const;
    double rateLoadingByAge(const EmeaOffshoreInstalmentInput& in) const;
    double rateLoadingForPeril(const EmeaOffshoreInstalmentInput& in) const;
    double rateCommissionForPeril(const EmeaOffshoreInstalmentInput& in) const;
    double rateReserveByClass(const EmeaOffshoreInstalmentInput& in) const;
    double rateLevyForPeril(const EmeaOffshoreInstalmentInput& in) const;
    double rateDiscountByRoute(const EmeaOffshoreInstalmentInput& in) const;
    double rateExcessByAge(const EmeaOffshoreInstalmentInput& in) const;
    double rateLevy(const EmeaOffshoreInstalmentInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
