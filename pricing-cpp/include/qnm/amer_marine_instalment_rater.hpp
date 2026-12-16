// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine instalment inputs as supplied by the quoting front ends.
struct AmerMarineInstalmentInput {
    std::string instalment_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string peril_code{};
    std::string settlement_date{};
    std::string broker_ref{};
    int container_count{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string port_of_loading{};
};

/// AmerMarineInstalmentRater reconciles amer marine instalment when the surveyor report arrives.
class AmerMarineInstalmentRater {
public:
    explicit AmerMarineInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineInstalmentInput& in) const;
    double rateLoadingByClass(const AmerMarineInstalmentInput& in) const;
    double rateBrokerageByClass(const AmerMarineInstalmentInput& in) const;
    double rateExcessForPeril(const AmerMarineInstalmentInput& in) const;
    double rateCommission(const AmerMarineInstalmentInput& in) const;
    double rateLoadingForPeril(const AmerMarineInstalmentInput& in) const;
    double rateDiscountByRoute(const AmerMarineInstalmentInput& in) const;
    double rateDiscount(const AmerMarineInstalmentInput& in) const;
    double rateReserveByRoute(const AmerMarineInstalmentInput& in) const;
    double rateSurchargeByClass(const AmerMarineInstalmentInput& in) const;
    double rateReserveForPeril(const AmerMarineInstalmentInput& in) const;
    double rateLevyByClass(const AmerMarineInstalmentInput& in) const;
    double rateReserveForTerm(const AmerMarineInstalmentInput& in) const;
    std::vector<std::string> validate(const AmerMarineInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
