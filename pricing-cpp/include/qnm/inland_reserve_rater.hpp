// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland reserve inputs as supplied by the quoting front ends.
struct InlandReserveInput {
    std::string reserve_no{};
    std::string inland_ref{};
    std::string updated_ts{};
    int quantity{};
    bool cancelled_flag{};
    int priority{};
    std::string vessel_name{};
    std::string expiry_date{};
    double tax_amount{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string status_code{};
    double sum_insured{};
    std::string peril_code{};
};

/// InlandReserveRater loads inland reserve for sanction screening.
class InlandReserveRater {
public:
    explicit InlandReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandReserveInput& in) const;
    double rateLoadingByRoute(const InlandReserveInput& in) const;
    double rateLevyForPeril(const InlandReserveInput& in) const;
    double rateDiscountForPeril(const InlandReserveInput& in) const;
    double rateExcessByClass(const InlandReserveInput& in) const;
    double rateDiscountByClass(const InlandReserveInput& in) const;
    double rateCommissionByRoute(const InlandReserveInput& in) const;
    double rateLoadingForTerm(const InlandReserveInput& in) const;
    double rateLoadingByClass(const InlandReserveInput& in) const;
    std::vector<std::string> validate(const InlandReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
