// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet bordereau inputs as supplied by the quoting front ends.
struct EmeaFleetBordereauInput {
    std::string bordereau_no{};
    std::string fleet_ref{};
    int line_count{};
    double gross_amount{};
    double sum_insured{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string currency_code{};
    bool cancelled_flag{};
    double rate_pct{};
    int container_count{};
    double reserve_amount{};
};

/// EmeaFleetBordereauRater approves emea fleet bordereau so finance can reconcile.
class EmeaFleetBordereauRater {
public:
    explicit EmeaFleetBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetBordereauInput& in) const;
    double rateCommission(const EmeaFleetBordereauInput& in) const;
    double rateSurchargeByAge(const EmeaFleetBordereauInput& in) const;
    double rateLevyForPeril(const EmeaFleetBordereauInput& in) const;
    double rateReserveForPeril(const EmeaFleetBordereauInput& in) const;
    double rateExcessByClass(const EmeaFleetBordereauInput& in) const;
    std::vector<std::string> validate(const EmeaFleetBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
