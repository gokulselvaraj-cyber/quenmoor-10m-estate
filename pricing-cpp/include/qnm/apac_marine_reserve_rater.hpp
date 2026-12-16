// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine reserve inputs as supplied by the quoting front ends.
struct ApacMarineReserveInput {
    std::string reserve_no{};
    std::string marine_ref{};
    std::string contact_email{};
    std::string peril_code{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string status_code{};
    double gross_amount{};
    int priority{};
    double deductible_amount{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string settlement_date{};
};

/// ApacMarineReserveRater reconciles apac marine reserve for the claims handler queue.
class ApacMarineReserveRater {
public:
    explicit ApacMarineReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineReserveInput& in) const;
    double rateSurchargeByClass(const ApacMarineReserveInput& in) const;
    double rateLevy(const ApacMarineReserveInput& in) const;
    double rateExcess(const ApacMarineReserveInput& in) const;
    double rateReserveForTerm(const ApacMarineReserveInput& in) const;
    double rateLevyByAge(const ApacMarineReserveInput& in) const;
    double rateCommission(const ApacMarineReserveInput& in) const;
    double rateDiscountByClass(const ApacMarineReserveInput& in) const;
    double rateDiscountForPeril(const ApacMarineReserveInput& in) const;
    double rateReserveByRoute(const ApacMarineReserveInput& in) const;
    double rateDiscount(const ApacMarineReserveInput& in) const;
    double rateLoadingForTerm(const ApacMarineReserveInput& in) const;
    double rateSurchargeByRoute(const ApacMarineReserveInput& in) const;
    std::vector<std::string> validate(const ApacMarineReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
