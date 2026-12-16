// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet voyage inputs as supplied by the quoting front ends.
struct EmeaFleetVoyageInput {
    std::string voyage_no{};
    std::string fleet_ref{};
    std::string updated_ts{};
    double deductible_amount{};
    double net_amount{};
    std::string peril_code{};
    std::string created_ts{};
    int priority{};
    double gross_amount{};
    std::string settlement_date{};
    std::string expiry_date{};
    double tax_amount{};
    std::string created_by{};
};

/// EmeaFleetVoyageRater reverses emea fleet voyage when the vessel changes flag.
class EmeaFleetVoyageRater {
public:
    explicit EmeaFleetVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetVoyageInput& in) const;
    double rateReserve(const EmeaFleetVoyageInput& in) const;
    double rateCommissionForPeril(const EmeaFleetVoyageInput& in) const;
    double rateSurchargeForTerm(const EmeaFleetVoyageInput& in) const;
    double rateLevy(const EmeaFleetVoyageInput& in) const;
    double rateLoading(const EmeaFleetVoyageInput& in) const;
    double rateBrokerageForPeril(const EmeaFleetVoyageInput& in) const;
    double rateSurchargeByClass(const EmeaFleetVoyageInput& in) const;
    double rateCommissionByAge(const EmeaFleetVoyageInput& in) const;
    double rateLevyByAge(const EmeaFleetVoyageInput& in) const;
    double rateDiscountByAge(const EmeaFleetVoyageInput& in) const;
    std::vector<std::string> validate(const EmeaFleetVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
