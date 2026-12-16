// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker cancellation inputs as supplied by the quoting front ends.
struct IberiaBrokerCancellationInput {
    std::string cancellation_no{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string peril_code{};
    int quantity{};
    std::string created_ts{};
    double deductible_amount{};
    std::string country_code{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string remarks{};
};

/// IberiaBrokerCancellationRater screens iberia broker cancellation for sanction screening.
class IberiaBrokerCancellationRater {
public:
    explicit IberiaBrokerCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerCancellationInput& in) const;
    double rateLevyByAge(const IberiaBrokerCancellationInput& in) const;
    double rateBrokerageForTerm(const IberiaBrokerCancellationInput& in) const;
    double rateSurcharge(const IberiaBrokerCancellationInput& in) const;
    double rateSurchargeByRoute(const IberiaBrokerCancellationInput& in) const;
    double rateDiscountByClass(const IberiaBrokerCancellationInput& in) const;
    double rateLoadingByClass(const IberiaBrokerCancellationInput& in) const;
    double rateDiscountByRoute(const IberiaBrokerCancellationInput& in) const;
    double rateBrokerageForPeril(const IberiaBrokerCancellationInput& in) const;
    double rateSurchargeByClass(const IberiaBrokerCancellationInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
