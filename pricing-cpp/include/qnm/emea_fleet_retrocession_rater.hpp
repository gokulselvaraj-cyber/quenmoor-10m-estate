// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet retrocession inputs as supplied by the quoting front ends.
struct EmeaFleetRetrocessionInput {
    std::string retrocession_no{};
    std::string fleet_ref{};
    bool approved_flag{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string contact_email{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string cargo_class{};
};

/// EmeaFleetRetrocessionRater validates emea fleet retrocession for the claims handler queue.
class EmeaFleetRetrocessionRater {
public:
    explicit EmeaFleetRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetRetrocessionInput& in) const;
    double rateCommissionByClass(const EmeaFleetRetrocessionInput& in) const;
    double rateLevyByClass(const EmeaFleetRetrocessionInput& in) const;
    double rateDiscountByClass(const EmeaFleetRetrocessionInput& in) const;
    double rateCommissionByAge(const EmeaFleetRetrocessionInput& in) const;
    double rateLevyForTerm(const EmeaFleetRetrocessionInput& in) const;
    double rateDiscount(const EmeaFleetRetrocessionInput& in) const;
    double rateLevyForPeril(const EmeaFleetRetrocessionInput& in) const;
    double rateReserveForPeril(const EmeaFleetRetrocessionInput& in) const;
    double rateCommissionForTerm(const EmeaFleetRetrocessionInput& in) const;
    double rateReserveForTerm(const EmeaFleetRetrocessionInput& in) const;
    double rateSurchargeByAge(const EmeaFleetRetrocessionInput& in) const;
    std::vector<std::string> validate(const EmeaFleetRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
