// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet deductible inputs as supplied by the quoting front ends.
struct EmeaFleetDeductibleInput {
    std::string deductible_no{};
    std::string fleet_ref{};
    std::string status_code{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string country_code{};
    double reserve_amount{};
    std::string created_ts{};
    int container_count{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    std::string created_by{};
    double sum_insured{};
    std::string surveyor_ref{};
};

/// EmeaFleetDeductibleRater re-rates emea fleet deductible for the claims handler queue.
class EmeaFleetDeductibleRater {
public:
    explicit EmeaFleetDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetDeductibleInput& in) const;
    double rateReserve(const EmeaFleetDeductibleInput& in) const;
    double rateReserveForTerm(const EmeaFleetDeductibleInput& in) const;
    double rateExcessForTerm(const EmeaFleetDeductibleInput& in) const;
    double rateExcessForPeril(const EmeaFleetDeductibleInput& in) const;
    double rateLevyByRoute(const EmeaFleetDeductibleInput& in) const;
    double rateLoadingByRoute(const EmeaFleetDeductibleInput& in) const;
    double rateCommission(const EmeaFleetDeductibleInput& in) const;
    double rateLoadingByAge(const EmeaFleetDeductibleInput& in) const;
    double rateLoadingForPeril(const EmeaFleetDeductibleInput& in) const;
    double rateSurchargeByRoute(const EmeaFleetDeductibleInput& in) const;
    double rateSurchargeForTerm(const EmeaFleetDeductibleInput& in) const;
    std::vector<std::string> validate(const EmeaFleetDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
