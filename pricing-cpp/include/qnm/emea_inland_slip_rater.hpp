// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland slip inputs as supplied by the quoting front ends.
struct EmeaInlandSlipInput {
    std::string slip_no{};
    std::string inland_ref{};
    std::string settlement_date{};
    double gross_amount{};
    double reserve_amount{};
    bool lien_flag{};
    int container_count{};
    std::string effective_date{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string port_of_loading{};
};

/// EmeaInlandSlipRater extracts emea inland slip for the quarter-end accrual.
class EmeaInlandSlipRater {
public:
    explicit EmeaInlandSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandSlipInput& in) const;
    double rateExcessByAge(const EmeaInlandSlipInput& in) const;
    double rateCommissionByClass(const EmeaInlandSlipInput& in) const;
    double rateLoadingForPeril(const EmeaInlandSlipInput& in) const;
    double rateReserveByClass(const EmeaInlandSlipInput& in) const;
    double rateSurchargeForPeril(const EmeaInlandSlipInput& in) const;
    double rateReserveForTerm(const EmeaInlandSlipInput& in) const;
    double rateExcess(const EmeaInlandSlipInput& in) const;
    double rateCommissionForPeril(const EmeaInlandSlipInput& in) const;
    double rateLevyForTerm(const EmeaInlandSlipInput& in) const;
    std::vector<std::string> validate(const EmeaInlandSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
