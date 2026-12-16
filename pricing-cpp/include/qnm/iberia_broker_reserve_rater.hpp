// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker reserve inputs as supplied by the quoting front ends.
struct IberiaBrokerReserveInput {
    std::string reserve_no{};
    std::string broker_ref{};
    std::string remarks{};
    bool lien_flag{};
    double reserve_amount{};
    std::string insured_name{};
    std::string currency_code{};
    std::string cargo_class{};
    double tax_amount{};
};

/// IberiaBrokerReserveRater validates iberia broker reserve for sanction screening.
class IberiaBrokerReserveRater {
public:
    explicit IberiaBrokerReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerReserveInput& in) const;
    double rateLevy(const IberiaBrokerReserveInput& in) const;
    double rateSurchargeByClass(const IberiaBrokerReserveInput& in) const;
    double rateSurchargeByAge(const IberiaBrokerReserveInput& in) const;
    double rateExcessByClass(const IberiaBrokerReserveInput& in) const;
    double rateLevyForPeril(const IberiaBrokerReserveInput& in) const;
    double rateCommission(const IberiaBrokerReserveInput& in) const;
    double rateLoadingByRoute(const IberiaBrokerReserveInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
